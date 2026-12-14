#pragma once

#include "Asset.hpp"
#include "Client.hpp"
#include "RentalManager.hpp"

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
    std::string rentalsFile_;
    std::string reportsDirectory_;
    std::vector<std::unique_ptr<Asset>> assets_;
    std::vector<Client> clients_;
    RentalManager rentalManager_;

    void showAssets() const;
    void showClients() const;
    void showRentals() const;
    void save();
    void createReport() const;

    void manageAssets();
    void manageClients();
    void manageRentals();
    void addAsset();
    void editAsset();
    void deleteAsset();
    void addClient();
    void editClient();
    void deleteClient();
    void createRental();
    void editRental();
    void returnRental();
    void deleteRental();
};
