#include "RentalManager.hpp"

#include "Asset.hpp"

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

const std::vector<std::unique_ptr<Asset>>& RentalManager::getAssets() const noexcept { return assets_; }
const std::vector<Client>& RentalManager::getClients() const noexcept { return clients_; }

void RentalManager::setLateFeePerDay(double fee) {
    if (fee < 0.0) throw std::invalid_argument("Kara za dzień nie może być ujemna.");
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

bool RentalManager::rentalIdExists(const std::string& id) const noexcept {
    for (const auto& rental : activeRentals_) if (rental.rentalId == id) return true;
    for (const auto& client : clients_)
        for (const auto& record : client.getHistory())
            if (record.getRentalId() == id) return true;
    return false;
}
