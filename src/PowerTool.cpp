#include "PowerTool.hpp"

#include <iomanip>
#include <sstream>
#include <stdexcept>

PowerTool::PowerTool() : weight(0.0), requiresInspection(false) {}

PowerTool::PowerTool(const std::string& assetId, const std::string& assetName,
                     double rate, const std::string& source, double toolWeight,
                     bool inspection, bool available)
    : Asset(assetId, assetName, rate, available), powerSource(source),
      weight(toolWeight), requiresInspection(inspection) {}

std::string PowerTool::getPowerSource() const { return powerSource; }
double PowerTool::getWeight() const { return weight; }
bool PowerTool::getRequiresInspection() const { return requiresInspection; }

double PowerTool::calculateRentalCost(int days) const {
    if (days < 0) throw std::invalid_argument("Liczba dni nie moze byc ujemna.");
    return dailyRate * days;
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
    in >> type >> std::quoted(id) >> std::quoted(name) >> dailyRate >> isAvailable
       >> std::quoted(powerSource) >> weight >> requiresInspection;
    if (!in || type != "POWER_TOOL") throw std::runtime_error("Niepoprawny rekord PowerTool.");
}
