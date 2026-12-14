#include "Asset.hpp"

Asset::Asset() : dailyRate(0.0), isAvailable(true) {}

Asset::Asset(const std::string& assetId, const std::string& assetName,
             double rate, bool available)
    : id(assetId), name(assetName), dailyRate(rate), isAvailable(available) {}

std::string Asset::getId() const { return id; }
std::string Asset::getName() const { return name; }
double Asset::getDailyRate() const { return dailyRate; }
bool Asset::getIsAvailable() const { return isAvailable; }
void Asset::setIsAvailable(bool available) { isAvailable = available; }
