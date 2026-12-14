#include "RentalManager.hpp"

#include "Asset.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

RentalManager::RentalManager(std::vector<std::unique_ptr<Asset>>& assets,
                             std::vector<Client>& clients, double lateFeePerDay)
    : assets_(assets), clients_(clients), lateFeePerDay_(lateFeePerDay) {
    setLateFeePerDay(lateFeePerDay);
}

RentalManager::RentalResult RentalManager::rentAsset(
    const std::string& rentalId, const std::string& assetId,
    const std::string& clientId, const std::string& rentalDate, int plannedDays) {
    if (rentalId.empty() || assetId.empty() || clientId.empty() || rentalDate.empty())
        return {false, "ID wypożyczenia, sprzętu, klienta i data są wymagane.", 0.0};
    if (plannedDays <= 0)
        return {false, "Planowana liczba dni musi być większa od zera.", 0.0};
    if (rentalIdExists(rentalId))
        return {false, "Wypożyczenie o podanym ID już istnieje.", 0.0};

    Asset* asset = findAsset(assetId);
    if (asset == nullptr) return {false, "Nie znaleziono sprzętu.", 0.0};
    if (!asset->isAvailable()) return {false, "Sprzęt jest już wypożyczony.", 0.0};
    Client* client = findClient(clientId);
    if (client == nullptr) return {false, "Nie znaleziono klienta.", 0.0};

    const double dailyCost = asset->calculateRentalCost();
    const double estimatedCost = dailyCost * plannedDays;
    if (!std::isfinite(dailyCost) || dailyCost < 0.0 || !std::isfinite(estimatedCost))
        return {false, "Aktywo zwróciło nieprawidłową stawkę wypożyczenia.", 0.0};
    client->addHistoryRecord(Client::HistoryRecord(
        rentalId, assetId, rentalDate, estimatedCost, "Wypożyczony"));
    try {
        activeRentals_.push_back({rentalId, assetId, clientId, rentalDate, plannedDays});
    } catch (...) {
        client->removeHistoryRecord(rentalId);
        throw;
    }
    asset->setAvailable(false);
    return {true, "Wypożyczenie zarejestrowane.", estimatedCost};
}

RentalManager::RentalResult RentalManager::returnAsset(
    const std::string& rentalId, const std::string& returnDate, int actualDays) {
    if (returnDate.empty()) return {false, "Data zwrotu jest wymagana.", 0.0};
    if (actualDays <= 0) return {false, "Liczba dni musi być większa od zera.", 0.0};

    ActiveRental* active = findActiveRental(rentalId);
    if (active == nullptr)
        return {false, "Nie znaleziono aktywnego wypożyczenia.", 0.0};

    Asset* asset = findAsset(active->assetId);
    Client* client = findClient(active->clientId);
    if (asset == nullptr || client == nullptr)
        return {false, "Brakuje sprzętu lub klienta powiązanego z wypożyczeniem.", 0.0};
    if (asset->isAvailable())
        return {false, "Niespójne dane: aktywne wypożyczenie ma dostępny sprzęt.", 0.0};
    Client::HistoryRecord* record = client->findHistoryRecord(rentalId);
    if (record == nullptr || record->getAssetId() != active->assetId ||
        record->getStatus() != "Wypożyczony")
        return {false, "Brakuje aktywnego wpisu w historii klienta.", 0.0};

    const double dailyCost = asset->calculateRentalCost();
    const double baseCost = dailyCost * actualDays;
    const int lateDays = actualDays > active->plannedDays
                             ? actualDays - active->plannedDays : 0;
    const double totalCost = baseCost + lateFeePerDay_ * lateDays;
    if (!std::isfinite(dailyCost) || dailyCost < 0.0 || !std::isfinite(totalCost))
        return {false, "Nie można obliczyć poprawnego kosztu wypożyczenia.", 0.0};

    std::string finalStatus = "Zwrócony: " + returnDate;
    record->setDate(returnDate);
    record->setCost(totalCost);
    record->setStatus(std::move(finalStatus));
    asset->setAvailable(true);
    activeRentals_.erase(std::remove_if(activeRentals_.begin(), activeRentals_.end(),
                                        [&](const ActiveRental& rental) {
                                            return rental.rentalId == rentalId;
                                        }), activeRentals_.end());
    return {true, lateDays > 0 ? "Sprzęt zwrócony; naliczono karę za opóźnienie."
                              : "Sprzęt zwrócony.", totalCost};
}

RentalManager::RentalResult RentalManager::restoreActiveRental(const ActiveRental& rental) {
    if (rental.rentalId.empty() || rental.assetId.empty() || rental.clientId.empty() ||
        rental.rentalDate.empty() || rental.plannedDays <= 0)
        return {false, "Nieprawidłowe dane aktywnego wypożyczenia z pliku.", 0.0};
    if (findActiveRental(rental.rentalId) != nullptr)
        return {false, "Aktywne wypożyczenie o tym ID jest już wczytane.", 0.0};
    for (const auto& current : activeRentals_)
        if (current.assetId == rental.assetId)
            return {false, "Sprzęt ma już przypisane inne aktywne wypożyczenie.", 0.0};

    Asset* asset = findAsset(rental.assetId);
    Client* client = findClient(rental.clientId);
    if (asset == nullptr || client == nullptr)
        return {false, "Wiersz wypożyczenia wskazuje nieistniejący sprzęt lub klienta.", 0.0};
    const Client::HistoryRecord* record = client->findHistoryRecord(rental.rentalId);
    if (record == nullptr || record->getAssetId() != rental.assetId ||
        record->getStatus() != "Wypożyczony")
        return {false, "Wiersz wypożyczenia nie zgadza się z historią klienta.", 0.0};

    activeRentals_.push_back(rental);
    asset->setAvailable(false);
    return {true, "Aktywne wypożyczenie zostało odtworzone z danych.", record->getCost()};
}

const std::vector<std::unique_ptr<Asset>>& RentalManager::getAssets() const noexcept { return assets_; }
const std::vector<Client>& RentalManager::getClients() const noexcept { return clients_; }

RentalManager::RentalResult RentalManager::addClient(Client client) {
    if (client.getId().empty() || client.getName().empty())
        return {false, "ID i nazwa klienta są wymagane.", 0.0};
    if (findClient(client.getId()) != nullptr)
        return {false, "Klient o podanym ID już istnieje.", 0.0};
    clients_.push_back(std::move(client));
    return {true, "Klient został dodany.", 0.0};
}

RentalManager::RentalResult RentalManager::updateClient(
    const std::string& clientId, const std::string& name, const std::string& contact) {
    if (name.empty()) return {false, "Nazwa klienta jest wymagana.", 0.0};
    Client* client = findClient(clientId);
    if (client == nullptr) return {false, "Nie znaleziono klienta.", 0.0};
    client->updateDetails(name, contact);
    return {true, "Dane klienta zostały zaktualizowane.", 0.0};
}

RentalManager::RentalResult RentalManager::removeClient(const std::string& clientId) {
    if (hasActiveRentals(clientId))
        return {false, "Nie można usunąć klienta z aktywnymi wypożyczeniami.", 0.0};
    for (auto it = clients_.begin(); it != clients_.end(); ++it) {
        if (it->getId() == clientId) {
            clients_.erase(it);
            return {true, "Klient został usunięty.", 0.0};
        }
    }
    return {false, "Nie znaleziono klienta.", 0.0};
}

const Client* RentalManager::findClientById(const std::string& clientId) const noexcept {
    return findClient(clientId);
}

bool RentalManager::hasActiveRentals(const std::string& clientId) const noexcept {
    for (const auto& rental : activeRentals_)
        if (rental.clientId == clientId) return true;
    return false;
}

RentalManager::RentalResult RentalManager::updateActiveRental(
    const std::string& rentalId, const std::string& rentalDate, int plannedDays) {
    if (rentalDate.empty() || plannedDays <= 0)
        return {false, "Data i dodatnia liczba planowanych dni są wymagane.", 0.0};
    ActiveRental* rental = findActiveRental(rentalId);
    if (rental == nullptr) return {false, "Nie znaleziono aktywnego wypożyczenia.", 0.0};
    Asset* asset = findAsset(rental->assetId);
    Client* client = findClient(rental->clientId);
    if (asset == nullptr || client == nullptr)
        return {false, "Niespójne dane: brakuje sprzętu lub klienta.", 0.0};
    Client::HistoryRecord* record = client->findHistoryRecord(rentalId);
    if (record == nullptr || record->getAssetId() != rental->assetId ||
        record->getStatus() != "Wypożyczony")
        return {false, "Niespójne dane: wpis aktywnego wypożyczenia nie istnieje.", 0.0};
    if (asset->isAvailable())
        return {false, "Niespójne dane: aktywne wypożyczenie ma dostępny sprzęt.", 0.0};

    const double dailyCost = asset->calculateRentalCost();
    const double estimatedCost = dailyCost * plannedDays;
    if (!std::isfinite(dailyCost) || dailyCost < 0.0 || !std::isfinite(estimatedCost))
        return {false, "Aktywo zwróciło nieprawidłową stawkę wypożyczenia.", 0.0};
    std::string updatedDate = rentalDate;
    record->setDate(rentalDate);
    record->setCost(estimatedCost);
    rental->rentalDate.swap(updatedDate);
    rental->plannedDays = plannedDays;
    return {true, "Aktywne wypożyczenie zostało zaktualizowane.", estimatedCost};
}

RentalManager::RentalResult RentalManager::correctHistoryRecord(
    const std::string& rentalId, const std::string& date, double cost,
    const std::string& status) {
    if (date.empty() || status.empty() || !std::isfinite(cost) || cost < 0.0)
        return {false, "Data i status są wymagane, a koszt musi być nieujemny.", 0.0};
    if (findActiveRental(rentalId) != nullptr)
        return {false, "Aktywne wypożyczenie edytuj przez updateActiveRental.", 0.0};

    for (auto& client : clients_) {
        auto* record = client.findHistoryRecord(rentalId);
        if (record != nullptr) {
            record->setDate(date);
            record->setCost(cost);
            record->setStatus(status);
            return {true, "Wpis historii został skorygowany.", cost};
        }
    }
    return {false, "Nie znaleziono wpisu historii.", 0.0};
}

RentalManager::RentalResult RentalManager::deleteRentalRecord(const std::string& rentalId) {
    ActiveRental* active = findActiveRental(rentalId);
    if (active != nullptr) {
        Asset* asset = findAsset(active->assetId);
        Client* client = findClient(active->clientId);
        if (asset == nullptr || client == nullptr)
            return {false, "Niespójne dane: brakuje sprzętu lub klienta.", 0.0};
        if (asset->isAvailable())
            return {false, "Niespójne dane: aktywne wypożyczenie ma dostępny sprzęt.", 0.0};
        const auto* record = client->findHistoryRecord(rentalId);
        if (record == nullptr || record->getAssetId() != active->assetId ||
            record->getStatus() != "Wypożyczony")
            return {false, "Niespójne dane: brakuje wpisu w historii klienta.", 0.0};
        asset->setAvailable(true);
        client->removeHistoryRecord(rentalId);
        activeRentals_.erase(std::remove_if(activeRentals_.begin(), activeRentals_.end(),
                                            [&](const ActiveRental& rental) {
                                                return rental.rentalId == rentalId;
                                            }), activeRentals_.end());
        return {true, "Aktywne wypożyczenie anulowano, a sprzęt zwolniono.", 0.0};
    }

    for (auto& client : clients_) {
        if (client.removeHistoryRecord(rentalId))
            return {true, "Wpis historii został usunięty.", 0.0};
    }
    return {false, "Nie znaleziono wpisu wypożyczenia.", 0.0};
}

const std::vector<RentalManager::ActiveRental>& RentalManager::getActiveRentals() const noexcept {
    return activeRentals_;
}

void RentalManager::setLateFeePerDay(double fee) {
    if (!std::isfinite(fee) || fee < 0.0)
        throw std::invalid_argument("Kara za dzień musi być nieujemną, skończoną kwotą.");
    lateFeePerDay_ = fee;
}

double RentalManager::getLateFeePerDay() const noexcept { return lateFeePerDay_; }

Asset* RentalManager::findAsset(const std::string& id) const noexcept {
    for (const auto& asset : assets_) {
        if (asset && asset->getId() == id) return asset.get();
    }
    return nullptr;
}

Client* RentalManager::findClient(const std::string& id) noexcept {
    for (auto& client : clients_) if (client.getId() == id) return &client;
    return nullptr;
}

const Client* RentalManager::findClient(const std::string& id) const noexcept {
    for (const auto& client : clients_) if (client.getId() == id) return &client;
    return nullptr;
}

RentalManager::ActiveRental* RentalManager::findActiveRental(const std::string& rentalId) noexcept {
    for (auto& rental : activeRentals_) if (rental.rentalId == rentalId) return &rental;
    return nullptr;
}

const RentalManager::ActiveRental* RentalManager::findActiveRental(
    const std::string& rentalId) const noexcept {
    for (const auto& rental : activeRentals_) if (rental.rentalId == rentalId) return &rental;
    return nullptr;
}

bool RentalManager::rentalIdExists(const std::string& id) const noexcept {
    for (const auto& rental : activeRentals_) if (rental.rentalId == id) return true;
    for (const auto& client : clients_)
        for (const auto& record : client.getHistory())
            if (record.getRentalId() == id) return true;
    return false;
}
