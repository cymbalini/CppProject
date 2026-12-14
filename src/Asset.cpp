#include "Asset.hpp"

#include <cmath>
#include <stdexcept>

Asset::Asset() : dailyRate(0.0), isAvailable(true) {}

Asset::Asset(const std::string& assetId, const std::string& assetName,
             double rate, bool available)
    : id(assetId), name(assetName), dailyRate(rate), isAvailable(available) {
    validateCommonData(id, name, dailyRate);
}

std::string Asset::getId() const { return id; }
std::string Asset::getName() const { return name; }
double Asset::getDailyRate() const { return dailyRate; }
bool Asset::getIsAvailable() const { return isAvailable; }

void Asset::setName(const std::string& newName) {
    if (newName.empty()) throw std::invalid_argument("Nazwa sprzętu nie może być pusta.");
    name = newName;
}

void Asset::setDailyRate(double newDailyRate) {
    if (!std::isfinite(newDailyRate) || newDailyRate < 0.0)
        throw std::invalid_argument("Stawka dzienna musi być liczbą nieujemną.");
    dailyRate = newDailyRate;
}

void Asset::setIsAvailable(bool available) { isAvailable = available; }

void Asset::validateCommonData(const std::string& assetId, const std::string& assetName,
                               double rate) {
    if (assetId.empty()) throw std::invalid_argument("ID sprzętu nie może być puste.");
    if (assetName.empty()) throw std::invalid_argument("Nazwa sprzętu nie może być pusta.");
    if (!std::isfinite(rate) || rate < 0.0)
        throw std::invalid_argument("Stawka dzienna musi być liczbą nieujemną.");
}
