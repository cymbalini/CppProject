#pragma once

#include "Client.hpp"

#include <memory>
#include <string>
#include <vector>

class Asset;

class RentalManager {
public:
    // Snapshot aktywnego wypożyczenia, dostępny dla FileManager/raportów.
    struct ActiveRental {
        std::string rentalId;
        std::string assetId;
        std::string clientId;
        std::string rentalDate;
        int plannedDays = 0;

        std::string serialize() const;
        static ActiveRental deserialize(const std::string& line);
    };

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
    // FileManager wywołuje tę metodę dla wierszy aktywnych wypożyczeń po wczytaniu plików.
    RentalResult restoreActiveRental(const ActiveRental& rental);

    // CRUD klientów. Usunięcie jest odrzucane, gdy klient ma aktywne wypożyczenie.
    RentalResult addClient(Client client);
    RentalResult updateClient(const std::string& clientId,
                              const std::string& name,
                              const std::string& contact);
    RentalResult removeClient(const std::string& clientId);
    const Client* findClientById(const std::string& clientId) const noexcept;
    bool hasActiveRentals(const std::string& clientId) const noexcept;

    // Edycja aktywnego wypożyczenia i korekta zakończonego wpisu historii.
    RentalResult updateActiveRental(const std::string& rentalId,
                                    const std::string& rentalDate,
                                    int plannedDays);
    RentalResult correctHistoryRecord(const std::string& rentalId,
                                      const std::string& date,
                                      double cost,
                                      const std::string& status);
    // Aktywne wypożyczenie jest anulowane, a sprzęt wraca do puli dostępnych.
    RentalResult deleteRentalRecord(const std::string& rentalId);

    const std::vector<std::unique_ptr<Asset>>& getAssets() const noexcept;
    const std::vector<Client>& getClients() const noexcept;
    const std::vector<ActiveRental>& getActiveRentals() const noexcept;
    void setLateFeePerDay(double fee);
    double getLateFeePerDay() const noexcept;

private:
    Asset* findAsset(const std::string& id) const noexcept;
    Client* findClient(const std::string& id) noexcept;
    const Client* findClient(const std::string& id) const noexcept;
    ActiveRental* findActiveRental(const std::string& rentalId) noexcept;
    const ActiveRental* findActiveRental(const std::string& rentalId) const noexcept;
    const ActiveRental* findActiveRentalForAsset(const std::string& assetId) const noexcept;
    bool rentalIdExists(const std::string& id) const noexcept;

    std::vector<std::unique_ptr<Asset>>& assets_;
    std::vector<Client>& clients_;
    std::vector<ActiveRental> activeRentals_;
    double lateFeePerDay_;
};
