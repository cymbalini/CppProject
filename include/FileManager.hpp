#pragma once

#include "Asset.hpp"
#include "Client.hpp"

#include <memory>
#include <string>
#include <vector>

class FileManager {
public:
    enum class RemoveAssetResult {
        Removed,
        NotFound,
        CurrentlyRented
    };

    static std::vector<std::unique_ptr<Asset>> loadAssets(const std::string& fileName);
    static void saveAssets(const std::string& fileName,
                           const std::vector<std::unique_ptr<Asset>>& assets);

    // CRUD: Menu (Osoba 3) moze dodawac, szukac, edytowac i usuwac pozycje,
    // a po zmianach zapisac kolekcje przez saveAssets().
    // RentalManager (Osoba 2) korzysta z tej samej kolekcji i zmienia dostepnosc.
    static Asset* findAsset(std::vector<std::unique_ptr<Asset>>& assets,
                            const std::string& id);
    static const Asset* findAsset(const std::vector<std::unique_ptr<Asset>>& assets,
                                  const std::string& id);
    static void addAsset(std::vector<std::unique_ptr<Asset>>& assets,
                         std::unique_ptr<Asset> asset);
    static bool updateAsset(std::vector<std::unique_ptr<Asset>>& assets,
                            const std::string& id, std::unique_ptr<Asset> updatedAsset);
    static RemoveAssetResult removeAsset(std::vector<std::unique_ptr<Asset>>& assets,
                                         const std::string& id);

    // Klientow i wypozyczenia zapisujemy po jednym rekordzie na linie.
    // Osoba 2 moze ustalic format rekordu i przekazywac go do tych metod.
    static std::vector<Client> loadClients(const std::string& fileName);
    static void saveClients(const std::string& fileName,
                            const std::vector<Client>& clients);
    static std::vector<std::string> loadRentals(const std::string& fileName);
    static void saveRentals(const std::string& fileName,
                            const std::vector<std::string>& rentals);
};
