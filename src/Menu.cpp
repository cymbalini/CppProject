#include "Menu.hpp"

#include "FileManager.hpp"
#include "ReportGenerator.hpp"

#include <chrono>
#include <ctime>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

namespace {
std::string projectPath(const std::string& path) {
    std::filesystem::path filePath(path);
    if (filePath.is_absolute()) return filePath.string();

    std::filesystem::path directory = std::filesystem::current_path();
    while (!std::filesystem::exists(directory / "data") &&
           directory.has_parent_path() && directory != directory.root_path()) {
        directory = directory.parent_path();
    }
    return (directory / filePath).string();
}

bool readChoice(const std::string& prompt, int& choice) {
    std::cout << prompt;
    if (std::cin >> choice) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return true;
    }
    if (std::cin.eof()) return false;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Niepoprawne dane. Wpisz numer opcji.\n";
    return true;
}

void notConnected(const char* operation, const char* owner, const char* method) {
    std::cout << "TODO: podpiac " << operation << " do " << owner << "::" << method
              << " po dolaczeniu warstwy logiki biznesowej.\n\n";
}
}

Menu::Menu(std::string assetsFile, std::string clientsFile, std::string reportsDirectory)
    : assetsFile_(projectPath(assetsFile)), clientsFile_(projectPath(clientsFile)),
      reportsDirectory_(projectPath(reportsDirectory)) {
    assets_ = FileManager::loadAssets(assetsFile_);
    clients_ = FileManager::loadClients(clientsFile_);
}

void Menu::showAssets() const {
    std::cout << '\n' << std::left << std::setw(14) << "ID" << std::setw(28) << "Nazwa"
              << std::setw(14) << "Stawka/doba" << "Status\n"
              << std::string(72, '-') << '\n';
    for (const auto& asset : assets_) {
        if (!asset) continue;
        std::cout << std::left << std::setw(14) << asset->getId().substr(0, 13)
                  << std::setw(28) << asset->getName().substr(0, 27)
                  << std::setw(14) << std::fixed << std::setprecision(2) << asset->getDailyRate()
                  << (asset->getIsAvailable() ? "Dostepny" : "Wypozyczony") << '\n';
    }
    if (assets_.empty()) std::cout << "Brak sprzetu.\n";
    std::cout << '\n';
}

void Menu::showClients() const {
    std::cout << "\nKLIENCI (" << clients_.size() << ")\n" << std::string(48, '-') << '\n';
    if (clients_.empty()) std::cout << "Brak zapisanych klientow.\n";
    for (std::size_t i = 0; i < clients_.size(); ++i)
        std::cout << std::setw(4) << i + 1 << " | " << clients_[i] << '\n';
    std::cout << '\n';
}

void Menu::save() {
    FileManager::saveAssets(assetsFile_, assets_);
    FileManager::saveClients(clientsFile_, clients_);
    // TODO (Osoba 1): dolaczyc FileManager::saveRentals po dodaniu tej metody.
    std::cout << "Zapisano dostepne dane.\n";
}

void Menu::createReport() const {
    std::filesystem::create_directories(reportsDirectory_);
    const auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::tm local{};
    if (const std::tm* value = std::localtime(&now)) local = *value;
    char fileName[32]{};
    std::strftime(fileName, sizeof(fileName), "raport_%Y-%m-%d.txt", &local);
    const std::string path = (std::filesystem::path(reportsDirectory_) / fileName).string();

    const std::vector<std::string> rentals; // TODO (Osoba 2): pobrac historie z RentalManager.
    const std::optional<double> revenue;    // TODO (Osoba 2): wyliczyc przychod z historii.
    const ReportData snapshot{assets_, clients_, rentals, revenue};
    ReportGenerator::generate(snapshot, path);
    std::cout << "Raport zapisano w: " << path << "\n\n";
}

void Menu::manageAssets() {
    int choice = -1;
    while (true) {
        std::cout << "--- SPRZET ---\n1. Przegladaj\n2. Dodaj\n3. Edytuj\n4. Usun\n0. Powrot\n";
        if (!readChoice("Wybor: ", choice) || choice == 0) return;
        switch (choice) {
            case 1: showAssets(); break;
            case 2: addAsset(); break;
            case 3: editAsset(); break;
            case 4: deleteAsset(); break;
            default: std::cout << "Nie ma takiej opcji.\n\n";
        }
    }
}

void Menu::manageClients() {
    int choice = -1;
    while (true) {
        std::cout << "--- KLIENCI ---\n1. Przegladaj\n2. Dodaj\n3. Edytuj\n4. Usun\n0. Powrot\n";
        if (!readChoice("Wybor: ", choice) || choice == 0) return;
        switch (choice) {
            case 1: showClients(); break;
            case 2: addClient(); break;
            case 3: editClient(); break;
            case 4: deleteClient(); break;
            default: std::cout << "Nie ma takiej opcji.\n\n";
        }
    }
}

void Menu::manageRentals() {
    int choice = -1;
    while (true) {
        std::cout << "--- WYPOZYCZENIA ---\n1. Przegladaj historie\n2. Wypozycz sprzet\n"
                     "3. Zarejestruj zwrot\n4. Usun rekord\n0. Powrot\n";
        if (!readChoice("Wybor: ", choice) || choice == 0) return;
        switch (choice) {
            case 1: notConnected("przegladanie historii", "RentalManager", "getRentalHistory"); break;
            case 2: createRental(); break;
            case 3: returnRental(); break;
            case 4: deleteRental(); break;
            default: std::cout << "Nie ma takiej opcji.\n\n";
        }
    }
}

void Menu::addAsset() { notConnected("dodawanie sprzetu", "RentalManager", "addAsset"); }
void Menu::editAsset() { notConnected("edycje sprzetu", "RentalManager", "updateAsset"); }
void Menu::deleteAsset() { notConnected("usuwanie sprzetu", "RentalManager", "removeAsset"); }
void Menu::addClient() { notConnected("dodawanie klienta", "RentalManager", "addClient"); }
void Menu::editClient() { notConnected("edycje klienta", "RentalManager", "updateClient"); }
void Menu::deleteClient() { notConnected("usuwanie klienta", "RentalManager", "removeClient"); }
void Menu::createRental() { notConnected("wypozyczenia", "RentalManager", "rentAsset"); }
void Menu::returnRental() { notConnected("zwrotu i naliczenia kosztu", "RentalManager", "returnAsset"); }
void Menu::deleteRental() { notConnected("usuwania rekordu wypozyczenia", "RentalManager", "removeRental"); }

void Menu::run() {
    bool running = true;
    while (running) {
        std::cout << "=== RENTTECH ===\n1. Zarzadzaj sprzetem\n2. Zarzadzaj klientami\n"
                     "3. Zarzadzaj wypozyczeniami\n4. Zapisz dane\n5. Generuj raport\n0. Zapisz i zakoncz\n";
        int choice = -1;
        if (!readChoice("Wybor: ", choice)) {
            try { save(); }
            catch (const std::exception& error) {
                std::cerr << "Blad zapisu przy zakonczeniu: " << error.what() << '\n';
            }
            break;
        }
        try {
            switch (choice) {
                case 0: save(); running = false; break;
                case 1: manageAssets(); break;
                case 2: manageClients(); break;
                case 3: manageRentals(); break;
                case 4: save(); break;
                case 5: createReport(); break;
                default: std::cout << "Nie ma takiej opcji. Sprobuj ponownie.\n\n";
            }
        } catch (const std::exception& error) {
            std::cerr << "Blad: " << error.what() << "\n\n";
        }
    }
}
