#include "FileManager.hpp"

#include "ITEquipment.hpp"
#include "PowerTool.hpp"

#include <fstream>
#include <stdexcept>

namespace {
void checkRead(const std::ifstream& file, const std::string& name) {
    if (file.bad()) throw std::ios::failure("Blad odczytu pliku: " + name);
}
}

std::vector<std::unique_ptr<Asset>> FileManager::loadAssets(const std::string& fileName) {
    std::ifstream file(fileName);
    if (!file.is_open()) throw std::ios::failure("Nie mozna otworzyc pliku: " + fileName);

    std::vector<std::unique_ptr<Asset>> assets;
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::unique_ptr<Asset> asset;
        if (line.rfind("POWER_TOOL ", 0) == 0) asset = std::make_unique<PowerTool>();
        else if (line.rfind("IT_EQUIPMENT ", 0) == 0) asset = std::make_unique<ITEquipment>();
        else throw std::runtime_error("Nieznany typ sprzetu w pliku: " + line);
        asset->deserialize(line);
        assets.push_back(std::move(asset));
    }
    checkRead(file, fileName);
    return assets;
}

void FileManager::saveAssets(const std::string& fileName,
                             const std::vector<std::unique_ptr<Asset>>& assets) {
    std::ofstream file(fileName);
    if (!file.is_open()) throw std::ios::failure("Nie mozna otworzyc pliku do zapisu: " + fileName);
    for (const auto& asset : assets) {
        if (asset) file << asset->serialize() << '\n';
    }
    file.flush();
    if (!file) throw std::ios::failure("Blad zapisu pliku: " + fileName);
}

std::vector<std::string> FileManager::loadClients(const std::string& fileName) {
    std::ifstream file(fileName);
    if (!file.is_open()) throw std::ios::failure("Nie mozna otworzyc pliku: " + fileName);
    std::vector<std::string> clients;
    std::string line;
    while (std::getline(file, line)) clients.push_back(line);
    checkRead(file, fileName);
    return clients;
}

void FileManager::saveClients(const std::string& fileName,
                              const std::vector<std::string>& clients) {
    std::ofstream file(fileName);
    if (!file.is_open()) throw std::ios::failure("Nie mozna otworzyc pliku do zapisu: " + fileName);
    for (const auto& client : clients) file << client << '\n';
    file.flush();
    if (!file) throw std::ios::failure("Blad zapisu pliku: " + fileName);
}
