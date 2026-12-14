#pragma once

#include "Asset.hpp"

#include <memory>
#include <string>
#include <vector>

class Menu {
public:
    Menu(std::string assetsFile, std::string clientsFile, std::string reportsDirectory);
    void run();

private:
    std::string assetsFile_;
    std::string clientsFile_;
    std::string reportsDirectory_;
    std::vector<std::unique_ptr<Asset>> assets_;
    std::vector<std::string> clients_;

    void showAssets() const;
    void showClients() const;
    void save();
    void createReport() const;
};
