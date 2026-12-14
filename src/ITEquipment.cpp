#include "ITEquipment.hpp"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

ITEquipment::ITEquipment() : ramGB(0), storageGB(0) {}

ITEquipment::ITEquipment(const std::string& assetId, const std::string& assetName,
                         double rate, const std::string& cpu, int memory,
                         int storage, const std::string& operatingSystem,
                         bool available)
    : Asset(assetId, assetName, rate, available), processor(cpu), ramGB(memory),
      storageGB(storage), os(operatingSystem) {
    setProcessor(cpu);
    setRamGB(memory);
    setStorageGB(storage);
    setOs(operatingSystem);
}

std::string ITEquipment::getProcessor() const { return processor; }
int ITEquipment::getRamGB() const { return ramGB; }
int ITEquipment::getStorageGB() const { return storageGB; }
std::string ITEquipment::getOs() const { return os; }

void ITEquipment::setProcessor(const std::string& newProcessor) {
    if (newProcessor.empty()) throw std::invalid_argument("Model procesora nie może być pusty.");
    processor = newProcessor;
}

void ITEquipment::setRamGB(int newRamGB) {
    if (newRamGB <= 0) throw std::invalid_argument("Pamięć RAM musi być większa od zera.");
    ramGB = newRamGB;
}

void ITEquipment::setStorageGB(int newStorageGB) {
    if (newStorageGB <= 0) throw std::invalid_argument("Pojemność dysku musi być większa od zera.");
    storageGB = newStorageGB;
}

void ITEquipment::setOs(const std::string& newOs) {
    if (newOs.empty()) throw std::invalid_argument("System operacyjny nie może być pusty.");
    os = newOs;
}

double ITEquipment::calculateRentalCost(int days) const {
    if (days < 0) throw std::invalid_argument("Liczba dni nie moze byc ujemna.");
    return dailyRate * days;
}

std::string ITEquipment::getDescription() const {
    std::ostringstream out;
    out << "Sprzęt IT " << name << " (ID: " << id << "), procesor: " << processor
        << ", RAM: " << ramGB << " GB, dysk: " << storageGB << " GB, system: " << os;
    return out.str();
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
    std::string loadedId;
    std::string loadedName;
    std::string loadedProcessor;
    std::string loadedOs;
    double loadedRate = 0.0;
    bool loadedAvailability = true;
    int loadedRamGB = 0;
    int loadedStorageGB = 0;
    in >> type >> std::quoted(loadedId) >> std::quoted(loadedName) >> loadedRate
       >> loadedAvailability >> std::quoted(loadedProcessor) >> loadedRamGB
       >> loadedStorageGB >> std::quoted(loadedOs);
    if (!in || type != "IT_EQUIPMENT") throw std::runtime_error("Niepoprawny rekord ITEquipment.");
    validateCommonData(loadedId, loadedName, loadedRate);
    setProcessor(loadedProcessor);
    setRamGB(loadedRamGB);
    setStorageGB(loadedStorageGB);
    setOs(loadedOs);
    id = loadedId;
    name = loadedName;
    dailyRate = loadedRate;
    isAvailable = loadedAvailability;
}
