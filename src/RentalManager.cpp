#include "RentalManager.hpp"

#include "Asset.hpp"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>

std::string RentalManager::ActiveRental::serialize() const {
    std::ostringstream out;
    out << std::quoted(rentalId) << ' ' << std::quoted(assetId) << ' '
        << std::quoted(clientId) << ' ' << std::quoted(rentalDate) << ' ' << plannedDays;
    return out.str();
}

RentalManager::ActiveRental RentalManager::ActiveRental::deserialize(const std::string& line) {
    std::istringstream in(line);
    ActiveRental rental;
    in >> std::quoted(rental.rentalId) >> std::quoted(rental.assetId)
       >> std::quoted(rental.clientId) >> std::quoted(rental.rentalDate)
       >> rental.plannedDays;
    in >> std::ws;
    if (!in.eof() || rental.rentalId.empty() || rental.assetId.empty() ||
        rental.clientId.empty() || rental.rentalDate.empty() || rental.plannedDays <= 0)
        throw std::runtime_error("Niepoprawny rekord aktywnego wypożyczenia.");
    return rental;
}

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
    if (!asset->getIsAvailable()) return {false, "Sprzęt jest już wypożyczony.", 0.0};
    Client* client = findClient(clientId);
    if (client == nullptr) return {false, "Nie znaleziono klienta.", 0.0};

    const double estimatedCost = asset->calculateRentalCost(plannedDays);
    asset->setIsAvailable(false);
    client->addHistoryRecord(Client::HistoryRecord(
        rentalId, assetId, rentalDate, estimatedCost, "Wypożyczony"));
    activeRentals_.push_back({rentalId, assetId, clientId, rentalDate, plannedDays});
    return {true, "Wypożyczenie zarejestrowane.", estimatedCost};
}

RentalManager::RentalResult RentalManager::returnAsset(
    const std::string& rentalId, const std::string& returnDate, int actualDays) {
    if (returnDate.empty()) return {false, "Data zwrotu jest wymagana.", 0.0};
    if (actualDays <= 0) return {false, "Liczba dni musi być większa od zera.", 0.0};

    auto rentalIt = activeRentals_.begin();
    while (rentalIt != activeRentals_.end() && rentalIt->rentalId != rentalId) ++rentalIt;
    if (rentalIt == activeRentals_.end())
        return {false, "Nie znaleziono aktywnego wypożyczenia.", 0.0};

    Asset* asset = findAsset(rentalIt->assetId);
    Client* client = findClient(rentalIt->clientId);
    if (asset == nullptr || client == nullptr)
        return {false, "Brakuje sprzętu lub klienta powiązanego z wypożyczeniem.", 0.0};
    Client::HistoryRecord* record = client->findHistoryRecord(rentalId);
    if (record == nullptr) return {false, "Brakuje wpisu w historii klienta.", 0.0};

    const double baseCost = asset->calculateRentalCost(actualDays);
    const int lateDays = actualDays > rentalIt->plannedDays
                             ? actualDays - rentalIt->plannedDays : 0;
    const double totalCost = baseCost + lateFeePerDay_ * lateDays;

    asset->setIsAvailable(true);
    record->setDate(returnDate);
    record->setCost(totalCost);
    record->setStatus("Zwrócony: " + returnDate);
    activeRentals_.erase(rentalIt);
    return {true, lateDays > 0 ? "Sprzęt zwrócony; naliczono karę za opóźnienie."
                              : "Sprzęt zwrócony.", totalCost};
}

RentalManager::RentalResult RentalManager::restoreActiveRental(const ActiveRental& rental) {
    if (rental.rentalId.empty() || rental.assetId.empty() || rental.clientId.empty() ||
        rental.rentalDate.empty() || rental.plannedDays <= 0)
        return {false, "Niepoprawne dane aktywnego wypożyczenia.", 0.0};
    if (findActiveRental(rental.rentalId) != nullptr)
        return {false, "Wypożyczenie o podanym ID już istnieje.", 0.0};
    if (findActiveRentalForAsset(rental.assetId) != nullptr)
        return {false, "Sprzęt ma już aktywne wypożyczenie.", 0.0};

    Asset* asset = findAsset(rental.assetId);
    Client* client = findClient(rental.clientId);
    if (asset == nullptr || client == nullptr)
        return {false, "Brakuje sprzętu lub klienta z aktywnego wypożyczenia.", 0.0};

    Client::HistoryRecord* history = nullptr;
    for (auto& savedClient : clients_) {
        Client::HistoryRecord* savedHistory = savedClient.findHistoryRecord(rental.rentalId);
        if (savedHistory == nullptr) continue;
        if (savedClient.getId() != rental.clientId || history != nullptr)
            return {false, "ID wypożyczenia występuje w innej historii.", 0.0};
        history = savedHistory;
    }
    if (history != nullptr &&
        (history->getAssetId() != rental.assetId || history->getStatus() != "Wypozyczony"))
        return {false, "Historia wypożyczenia nie pasuje do aktywnego rekordu.", 0.0};

    const double estimatedCost = asset->calculateRentalCost(rental.plannedDays);
    if (history == nullptr) {
        client->addHistoryRecord(Client::HistoryRecord(
            rental.rentalId, rental.assetId, rental.rentalDate, estimatedCost, "Wypozyczony"));
    } else if (history->getAssetId() != rental.assetId) {
        return {false, "Historia wypożyczenia wskazuje inny sprzęt.", 0.0};
    }
    asset->setIsAvailable(false);
    activeRentals_.push_back(rental);
    return {true, "Aktywne wypożyczenie wczytane.", estimatedCost};
}

RentalManager::RentalResult RentalManager::addClient(Client client) {
    if (client.getId().empty() || client.getName().empty())
        return {false, "Klient musi mieć ID i nazwę.", 0.0};
    if (findClient(client.getId()) != nullptr)
        return {false, "Klient o podanym ID już istnieje.", 0.0};
    clients_.push_back(std::move(client));
    return {true, "Klient zostal dodany.", 0.0};
}

RentalManager::RentalResult RentalManager::updateClient(
    const std::string& clientId, const std::string& name, const std::string& contact) {
    if (name.empty()) return {false, "Nazwa klienta nie może być pusta.", 0.0};
    Client* client = findClient(clientId);
    if (client == nullptr) return {false, "Nie znaleziono klienta.", 0.0};
    client->updateDetails(name, contact);
    return {true, "Dane klienta zostały zmienione.", 0.0};
}

RentalManager::RentalResult RentalManager::removeClient(const std::string& clientId) {
    for (auto client = clients_.begin(); client != clients_.end(); ++client) {
        if (client->getId() != clientId) continue;
        if (hasActiveRentals(clientId))
            return {false, "Nie można usunąć klienta z aktywnym wypożyczeniem.", 0.0};
        clients_.erase(client);
        return {true, "Klient został usunięty.", 0.0};
    }
    return {false, "Nie znaleziono klienta.", 0.0};
}

const Client* RentalManager::findClientById(const std::string& clientId) const noexcept {
    return findClient(clientId);
}

bool RentalManager::hasActiveRentals(const std::string& clientId) const noexcept {
    for (const auto& rental : activeRentals_) {
        if (rental.clientId == clientId) return true;
    }
    return false;
}

RentalManager::RentalResult RentalManager::updateActiveRental(
    const std::string& rentalId, const std::string& rentalDate, int plannedDays) {
    if (rentalDate.empty() || plannedDays <= 0)
        return {false, "Data i planowana liczba dni sa wymagane.", 0.0};
    ActiveRental* rental = findActiveRental(rentalId);
    if (rental == nullptr) return {false, "Nie znaleziono aktywnego wypożyczenia.", 0.0};
    Asset* asset = findAsset(rental->assetId);
    Client* client = findClient(rental->clientId);
    if (asset == nullptr || client == nullptr)
        return {false, "Brakuje sprzętu lub klienta z wypożyczenia.", 0.0};
    Client::HistoryRecord* history = client->findHistoryRecord(rentalId);
    if (history == nullptr) return {false, "Brakuje wpisu w historii klienta.", 0.0};

    rental->rentalDate = rentalDate;
    rental->plannedDays = plannedDays;
    const double cost = asset->calculateRentalCost(plannedDays);
    history->setDate(rentalDate);
    history->setCost(cost);
    return {true, "Wypożyczenie zostało zmienione.", cost};
}

RentalManager::RentalResult RentalManager::correctHistoryRecord(
    const std::string& rentalId, const std::string& date,
    double cost, const std::string& status) {
    if (date.empty() || status.empty() || !std::isfinite(cost) || cost < 0.0)
        return {false, "Data, status i nieujemny koszt sa wymagane.", 0.0};
    if (findActiveRental(rentalId) != nullptr)
        return {false, "Aktywne wypożyczenie edytuj przez opcję edycji wypożyczenia.", 0.0};
    for (auto& client : clients_) {
        Client::HistoryRecord* history = client.findHistoryRecord(rentalId);
        if (history == nullptr) continue;
        history->setDate(date);
        history->setCost(cost);
        history->setStatus(status);
        return {true, "Wpis historii zostal poprawiony.", cost};
    }
    return {false, "Nie znaleziono wpisu historii.", 0.0};
}

RentalManager::RentalResult RentalManager::deleteRentalRecord(const std::string& rentalId) {
    ActiveRental* active = findActiveRental(rentalId);
    if (active != nullptr) {
        const std::string assetId = active->assetId;
        const std::string clientId = active->clientId;
        Asset* asset = findAsset(assetId);
        Client* client = findClient(clientId);
        if (asset != nullptr) asset->setIsAvailable(true);
        if (client != nullptr) client->removeHistoryRecord(rentalId);
        for (auto rental = activeRentals_.begin(); rental != activeRentals_.end(); ++rental) {
            if (rental->rentalId == rentalId) {
                activeRentals_.erase(rental);
                break;
            }
        }
        return {true, "Aktywne wypożyczenie zostało anulowane.", 0.0};
    }
    for (auto& client : clients_) {
        if (client.removeHistoryRecord(rentalId))
            return {true, "Wpis historii został usunięty.", 0.0};
    }
    return {false, "Nie znaleziono wypożyczenia.", 0.0};
}

const std::vector<std::unique_ptr<Asset>>& RentalManager::getAssets() const noexcept { return assets_; }
const std::vector<Client>& RentalManager::getClients() const noexcept { return clients_; }
const std::vector<RentalManager::ActiveRental>& RentalManager::getActiveRentals() const noexcept {
    return activeRentals_;
}

void RentalManager::setLateFeePerDay(double fee) {
    if (!std::isfinite(fee) || fee < 0.0)
        throw std::invalid_argument("Kara za dzień musi być nieujemna.");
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
    for (auto& rental : activeRentals_) {
        if (rental.rentalId == rentalId) return &rental;
    }
    return nullptr;
}

const RentalManager::ActiveRental* RentalManager::findActiveRental(
    const std::string& rentalId) const noexcept {
    for (const auto& rental : activeRentals_) {
        if (rental.rentalId == rentalId) return &rental;
    }
    return nullptr;
}

const RentalManager::ActiveRental* RentalManager::findActiveRentalForAsset(
    const std::string& assetId) const noexcept {
    for (const auto& rental : activeRentals_) {
        if (rental.assetId == assetId) return &rental;
    }
    return nullptr;
}

bool RentalManager::rentalIdExists(const std::string& id) const noexcept {
    for (const auto& rental : activeRentals_) if (rental.rentalId == id) return true;
    for (const auto& client : clients_)
        for (const auto& record : client.getHistory())
            if (record.getRentalId() == id) return true;
    return false;
}
