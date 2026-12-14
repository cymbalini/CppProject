#include "PowerTool.hpp"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

PowerTool::PowerTool() : weight(0.0), requiresInspection(false) {}

PowerTool::PowerTool(const std::string& assetId, const std::string& assetName,
                     double rate, const std::string& source, double toolWeight,
                     bool inspection, bool available)
    : Asset(assetId, assetName, rate, available), powerSource(source),
      weight(toolWeight), requiresInspection(inspection) {
    setPowerSource(source);
    setWeight(toolWeight);
}

std::string PowerTool::getPowerSource() const { return powerSource; }
double PowerTool::getWeight() const { return weight; }
bool PowerTool::getRequiresInspection() const { return requiresInspection; }

void PowerTool::setPowerSource(const std::string& source) {
    if (source != "spalinowe" && source != "elektryczne")
        throw std::invalid_argument("Źródło zasilania musi być spalinowe albo elektryczne.");
    powerSource = source;
}

void PowerTool::setWeight(double newWeight) {
    if (!std::isfinite(newWeight) || newWeight <= 0.0)
        throw std::invalid_argument("Waga narzędzia musi być większa od zera.");
    weight = newWeight;
}

void PowerTool::setRequiresInspection(bool required) { requiresInspection = required; }

double PowerTool::calculateRentalCost(int days) const {
    if (days < 0) throw std::invalid_argument("Liczba dni nie może być ujemna.");
    return dailyRate * days;
}

std::string PowerTool::getDescription() const {
    std::ostringstream out;
    out << "Narzędzie " << name << " (ID: " << id << "), źródło: " << powerSource
        << ", waga: " << weight << " kg, przegląd: "
        << (requiresInspection ? "wymagany" : "niewymagany");
    return out.str();
}

std::string PowerTool::serialize() const {
    std::ostringstream out;
    out << "POWER_TOOL " << std::quoted(id) << ' ' << std::quoted(name) << ' '
        << dailyRate << ' ' << isAvailable << ' ' << std::quoted(powerSource) << ' '
        << weight << ' ' << requiresInspection;
    return out.str();
}

void PowerTool::deserialize(const std::string& line) {
    std::istringstream in(line);
    std::string type;
    std::string loadedId;
    std::string loadedName;
    std::string loadedPowerSource;
    double loadedRate = 0.0;
    double loadedWeight = 0.0;
    bool loadedAvailability = true;
    bool loadedInspection = false;
    in >> type >> std::quoted(loadedId) >> std::quoted(loadedName) >> loadedRate
       >> loadedAvailability >> std::quoted(loadedPowerSource) >> loadedWeight
       >> loadedInspection;
    if (!in || type != "POWER_TOOL") throw std::runtime_error("Niepoprawny rekord PowerTool.");
    validateCommonData(loadedId, loadedName, loadedRate);
    setPowerSource(loadedPowerSource);
    setWeight(loadedWeight);
    id = loadedId;
    name = loadedName;
    dailyRate = loadedRate;
    isAvailable = loadedAvailability;
    requiresInspection = loadedInspection;
}
