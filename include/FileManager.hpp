#pragma once

#include "Asset.hpp"

#include <memory>
#include <string>
#include <vector>

class FileManager {
public:
    static std::vector<std::unique_ptr<Asset>> loadAssets(const std::string& fileName);
    static void saveAssets(const std::string& fileName,
                           const std::vector<std::unique_ptr<Asset>>& assets);

    // Client records are kept as text until the Client class is connected to this layer.
    static std::vector<std::string> loadClients(const std::string& fileName);
    static void saveClients(const std::string& fileName,
                            const std::vector<std::string>& clients);
};
