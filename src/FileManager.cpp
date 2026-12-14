#include "FileManager.hpp"

#include "ITEquipment.hpp"
#include "PowerTool.hpp"

#include <fstream>
#include <stdexcept>

namespace {
void checkRead(const std::ifstream& file, const std::string& name) {
    if (file.bad()) throw std::ios::failure("Błąd odczytu pliku: " + name);
}
}

std::vector<std::unique_ptr<Asset>> FileManager::loadAssets(const std::string& fileName) {
    std::ifstream file(fileName);
    if (!file.is_open()) throw std::ios::failure("Nie można otworzyć pliku: " + fileName);

    std::vector<std::unique_ptr<Asset>> assets;
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::unique_ptr<Asset> asset;
        if (line.rfind("POWER_TOOL ", 0) == 0) asset = std::make_unique<PowerTool>();
        else if (line.rfind("IT_EQUIPMENT ", 0) == 0) asset = std::make_unique<ITEquipment>();
        else throw std::runtime_error("Nieznany typ sprzętu w pliku: " + line);
        asset->deserialize(line);
        addAsset(assets, std::move(asset));
    }
    checkRead(file, fileName);
    return assets;
}

void FileManager::saveAssets(const std::string& fileName,
                             const std::vector<std::unique_ptr<Asset>>& assets) {
    std::ofstream file(fileName);
    if (!file.is_open()) throw std::ios::failure("Nie można otworzyć pliku do zapisu: " + fileName);
    for (const auto& asset : assets) {
        if (asset) file << asset->serialize() << '\n';
    }
    file.flush();
    if (!file) throw std::ios::failure("Błąd zapisu pliku: " + fileName);
}

Asset* FileManager::findAsset(std::vector<std::unique_ptr<Asset>>& assets,
                              const std::string& id) {
    for (auto& asset : assets) {
        if (asset && asset->getId() == id) return asset.get();
    }
    return nullptr;
}

const Asset* FileManager::findAsset(const std::vector<std::unique_ptr<Asset>>& assets,
                                    const std::string& id) {
    for (const auto& asset : assets) {
        if (asset && asset->getId() == id) return asset.get();
    }
    return nullptr;
}

void FileManager::addAsset(std::vector<std::unique_ptr<Asset>>& assets,
                           std::unique_ptr<Asset> asset) {
    if (!asset) throw std::invalid_argument("Nie można dodać pustego sprzętu.");
    if (asset->getId().empty() || asset->getName().empty())
        throw std::invalid_argument("Sprzęt musi mieć ID i nazwę.");
    if (findAsset(assets, asset->getId()) != nullptr)
        throw std::invalid_argument("Sprzęt o takim ID już istnieje.");
    assets.push_back(std::move(asset));
}

bool FileManager::updateAsset(std::vector<std::unique_ptr<Asset>>& assets,
                              const std::string& id,
                              std::unique_ptr<Asset> updatedAsset) {
    if (!updatedAsset) throw std::invalid_argument("Nowe dane sprzętu są puste.");
    Asset* currentAsset = findAsset(assets, id);
    if (currentAsset == nullptr) return false;
    if (updatedAsset->getId() != id)
        throw std::invalid_argument("ID sprzętu nie może być zmienione podczas edycji.");

    updatedAsset->setIsAvailable(currentAsset->getIsAvailable());
    for (auto& asset : assets) {
        if (asset && asset->getId() == id) {
            asset = std::move(updatedAsset);
            return true;
        }
    }
    return false;
}

FileManager::RemoveAssetResult FileManager::removeAsset(
    std::vector<std::unique_ptr<Asset>>& assets, const std::string& id) {
    for (auto asset = assets.begin(); asset != assets.end(); ++asset) {
        if (!*asset || (*asset)->getId() != id) continue;
        if (!(*asset)->getIsAvailable()) return RemoveAssetResult::CurrentlyRented;
        assets.erase(asset);
        return RemoveAssetResult::Removed;
    }
    return RemoveAssetResult::NotFound;
}

std::vector<Client> FileManager::loadClients(const std::string& fileName) {
    std::ifstream file(fileName);
    if (!file.is_open()) throw std::ios::failure("Nie można otworzyć pliku: " + fileName);
    std::vector<Client> clients;
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        Client client;
        client.deserialize(line);
        for (const auto& savedClient : clients) {
            if (savedClient.getId() == client.getId())
                throw std::runtime_error("Powtorzone ID klienta: " + client.getId());
        }
        clients.push_back(std::move(client));
    }
    checkRead(file, fileName);
    return clients;
}

void FileManager::saveClients(const std::string& fileName,
                              const std::vector<Client>& clients) {
    std::ofstream file(fileName);
    if (!file.is_open()) throw std::ios::failure("Nie można otworzyć pliku do zapisu: " + fileName);
    for (const auto& client : clients) file << client.serialize() << '\n';
    file.flush();
    if (!file) throw std::ios::failure("Błąd zapisu pliku: " + fileName);
}

std::vector<std::string> FileManager::loadRentals(const std::string& fileName) {
    std::ifstream file(fileName);
    if (!file.is_open()) throw std::ios::failure("Nie można otworzyć pliku: " + fileName);
    std::vector<std::string> rentals;
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty()) rentals.push_back(line);
    }
    checkRead(file, fileName);
    return rentals;
}

void FileManager::saveRentals(const std::string& fileName,
                              const std::vector<std::string>& rentals) {
    std::ofstream file(fileName);
    if (!file.is_open()) throw std::ios::failure("Nie można otworzyć pliku do zapisu: " + fileName);
    for (const auto& rental : rentals) file << rental << '\n';
    file.flush();
    if (!file) throw std::ios::failure("Błąd zapisu pliku: " + fileName);
}
