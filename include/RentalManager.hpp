#pragma once

#include "Client.hpp"

#include <memory>
#include <string>
#include <vector>

class Asset;

class RentalManager {
public:
    struct RentalResult {
        bool success = false;
        std::string message;
        double totalCost = 0.0;
        explicit operator bool() const noexcept { return success; }
    };

    RentalManager(std::vector<std::unique_ptr<Asset>>& assets,
                  std::vector<Client>& clients,
                  double lateFeePerDay = 10.0);

    RentalResult rentAsset(const std::string& rentalId,
                           const std::string& assetId,
                           const std::string& clientId,
                           const std::string& rentalDate,
                           int plannedDays);
    RentalResult returnAsset(const std::string& rentalId,
                             const std::string& returnDate,
                             int actualDays);

    const std::vector<std::unique_ptr<Asset>>& getAssets() const noexcept;
    const std::vector<Client>& getClients() const noexcept;
    void setLateFeePerDay(double fee);
    double getLateFeePerDay() const noexcept;

private:
    struct ActiveRental {
        std::string rentalId;
        std::string assetId;
        std::string clientId;
        std::string rentalDate;
        int plannedDays;
    };

    Asset* findAsset(const std::string& id) const noexcept;
    Client* findClient(const std::string& id) noexcept;
    bool rentalIdExists(const std::string& id) const noexcept;

    std::vector<std::unique_ptr<Asset>>& assets_;
    std::vector<Client>& clients_;
    std::vector<ActiveRental> activeRentals_;
    double lateFeePerDay_;
};
