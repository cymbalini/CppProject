#include "ITEquipment.hpp"

#include <iomanip>
#include <sstream>
#include <stdexcept>

ITEquipment::ITEquipment() : ramGB(0), storageGB(0) {}

ITEquipment::ITEquipment(const std::string& assetId, const std::string& assetName,
                         double rate, const std::string& cpu, int memory,
                         int storage, const std::string& operatingSystem,
                         bool available)
    : Asset(assetId, assetName, rate, available), processor(cpu), ramGB(memory),
      storageGB(storage), os(operatingSystem) {}

std::string ITEquipment::getProcessor() const { return processor; }
int ITEquipment::getRamGB() const { return ramGB; }
int ITEquipment::getStorageGB() const { return storageGB; }
std::string ITEquipment::getOs() const { return os; }

double ITEquipment::calculateRentalCost(int days) const {
    if (days < 0) throw std::invalid_argument("Liczba dni nie moze byc ujemna.");
    return dailyRate * days;
}

std::string ITEquipment::serialize() const {
    std::ostringstream out;
    out << "IT_EQUIPMENT " << std::quoted(id) << ' ' << std::quoted(name) << ' '
        << dailyRate << ' ' << isAvailable << ' ' << std::quoted(processor) << ' '
        << ramGB << ' ' << storageGB << ' ' << std::quoted(os);
    return out.str();
}

void ITEquipment::deserialize(const std::string& line) {
    std::istringstream in(line);
    std::string type;
    in >> type >> std::quoted(id) >> std::quoted(name) >> dailyRate >> isAvailable
       >> std::quoted(processor) >> ramGB >> storageGB >> std::quoted(os);
    if (!in || type != "IT_EQUIPMENT") throw std::runtime_error("Niepoprawny rekord ITEquipment.");
}
