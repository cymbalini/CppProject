#include "Menu.hpp"

#include "FileManager.hpp"
#include "ITEquipment.hpp"
#include "PowerTool.hpp"
#include "ReportGenerator.hpp"

#include <chrono>
#include <cmath>
#include <ctime>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <limits>
#include <optional>
#include <sstream>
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

bool readLine(const std::string& prompt, std::string& value) {
    std::cout << prompt;
    return static_cast<bool>(std::getline(std::cin, value));
}

template <typename Number>
bool readNumber(const std::string& prompt, Number& value) {
    std::string line;
    if (!readLine(prompt, line)) return false;
    std::istringstream input(line);
    if (!(input >> value)) {
        std::cout << "Wpisz poprawną liczbę.\n";
        return false;
    }
    input >> std::ws;
    if (!input.eof()) {
        std::cout << "Wpisz poprawną liczbę.\n";
        return false;
    }
    return true;
}

bool readYesNo(const std::string& prompt, bool& value) {
    std::string answer;
    if (!readLine(prompt, answer)) return false;
    if (answer == "t" || answer == "tak" || answer == "1") value = true;
    else if (answer == "n" || answer == "nie" || answer == "0") value = false;
    else {
        std::cout << "Wpisz tak albo nie.\n";
        return false;
    }
    return true;
}

void printResult(const RentalManager::RentalResult& result) {
    std::cout << result.message;
    if (result.success && result.totalCost > 0.0)
        std::cout << " Koszt: " << std::fixed << std::setprecision(2)
                  << result.totalCost << " PLN.";
    std::cout << "\n\n";
}

std::string historyLine(const Client& client, const Client::HistoryRecord& record) {
    std::ostringstream line;
    line << "Wypożyczenie " << record.getRentalId() << " | klient: " << client.getName()
         << " | sprzęt: " << record.getAssetId() << " | data: " << record.getDate()
         << " | koszt: " << std::fixed << std::setprecision(2) << record.getCost()
         << " PLN | status: " << record.getStatus();
    return line.str();
}
}

Menu::Menu(std::string assetsFile, std::string clientsFile, std::string reportsDirectory)
    : assetsFile_(projectPath(assetsFile)), clientsFile_(projectPath(clientsFile)),
      rentalsFile_(projectPath("data/rentals.txt")),
      reportsDirectory_(projectPath(reportsDirectory)), rentalManager_(assets_, clients_) {
    assets_ = FileManager::loadAssets(assetsFile_);
    clients_ = FileManager::loadClients(clientsFile_);

    for (const auto& line : FileManager::loadRentals(rentalsFile_)) {
        const auto result = rentalManager_.restoreActiveRental(
            RentalManager::ActiveRental::deserialize(line));
        if (!result.success) throw std::runtime_error(result.message);
    }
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
                  << (asset->getIsAvailable() ? "Dostepny" : "Wypozyczony") << '\n'
                  << "  " << asset->getDescription() << '\n';
    }
    if (assets_.empty()) std::cout << "Brak sprzętu.\n";
    std::cout << '\n';
}

void Menu::showClients() const {
    std::cout << "\nKLIENCI (" << clients_.size() << ")\n" << std::string(64, '-') << '\n';
    if (clients_.empty()) std::cout << "Brak zapisanych klientów.\n";
    for (const auto& client : clients_)
        std::cout << client.getId() << " | " << client.getName() << " | "
                  << client.getContact() << " | historia: " << client.getHistory().size() << '\n';
    std::cout << '\n';
}

void Menu::showRentals() const {
    std::cout << "\nHISTORIA WYPOŻYCZEŃ\n" << std::string(72, '-') << '\n';
    bool found = false;
    for (const auto& client : clients_) {
        for (const auto& record : client.getHistory()) {
            std::cout << historyLine(client, record) << '\n';
            found = true;
        }
    }
    if (!found) std::cout << "Brak wypożyczeń.\n";
    std::cout << "\nAKTYWNE WYPOZYCZENIA\n";
    for (const auto& rental : rentalManager_.getActiveRentals()) {
        std::cout << rental.rentalId << " | sprzęt: " << rental.assetId
                  << " | klient: " << rental.clientId << " | data: " << rental.rentalDate
                  << " | plan: " << rental.plannedDays << " dni\n";
    }
    std::cout << '\n';
}

void Menu::save() {
    FileManager::saveAssets(assetsFile_, assets_);
    FileManager::saveClients(clientsFile_, clients_);
    std::vector<std::string> rentalLines;
    for (const auto& rental : rentalManager_.getActiveRentals())
        rentalLines.push_back(rental.serialize());
    FileManager::saveRentals(rentalsFile_, rentalLines);
    std::cout << "Zapisano dane.\n\n";
}

void Menu::createReport() const {
    std::filesystem::create_directories(reportsDirectory_);
    const auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::tm local{};
    if (const std::tm* value = std::localtime(&now)) local = *value;
    char fileName[32]{};
    std::strftime(fileName, sizeof(fileName), "raport_%Y-%m-%d.txt", &local);
    const std::string path = (std::filesystem::path(reportsDirectory_) / fileName).string();

    std::vector<std::string> clientLines;
    std::vector<std::string> rentalLines;
    double revenueTotal = 0.0;
    bool hasRevenue = false;
    for (const auto& client : clients_) {
        clientLines.push_back(client.getId() + " | " + client.getName() + " | " + client.getContact());
        for (const auto& record : client.getHistory()) {
            rentalLines.push_back(historyLine(client, record));
            if (record.getStatus() != "Wypozyczony") {
                revenueTotal += record.getCost();
                hasRevenue = true;
            }
        }
    }
    std::optional<double> revenue;
    if (hasRevenue) revenue = revenueTotal;
    const ReportData snapshot{assets_, clientLines, rentalLines, revenue};
    ReportGenerator::generate(snapshot, path);
    std::cout << "Raport zapisano w: " << path << "\n\n";
}

void Menu::manageAssets() {
    int choice = -1;
    while (true) {
    std::cout << "--- SPRZĘT ---\n1. Przeglądaj\n2. Dodaj\n3. Edytuj\n4. Usuń\n0. Powrót\n";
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
        std::cout << "--- KLIENCI ---\n1. Przeglądaj\n2. Dodaj\n3. Edytuj\n4. Usuń\n0. Powrót\n";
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
        std::cout << "--- WYPOŻYCZENIA ---\n1. Przeglądaj historię\n2. Wypożycz sprzęt\n"
                     "3. Edytuj rekord\n4. Zarejestruj zwrot\n5. Usuń rekord\n0. Powrót\n";
        if (!readChoice("Wybor: ", choice) || choice == 0) return;
        switch (choice) {
            case 1: showRentals(); break;
            case 2: createRental(); break;
            case 3: editRental(); break;
            case 4: returnRental(); break;
            case 5: deleteRental(); break;
            default: std::cout << "Nie ma takiej opcji.\n\n";
        }
    }
}

void Menu::addAsset() {
    int type = 0;
    if (!readChoice("Typ sprzętu: 1. Narzędzie, 2. Sprzęt IT: ", type)) return;
    if (type != 1 && type != 2) {
        std::cout << "Niepoprawny typ sprzętu.\n\n";
        return;
    }
    std::string id, name;
    double rate = 0.0;
    if (!readLine("ID: ", id) || !readLine("Nazwa: ", name) ||
        !readNumber("Stawka za dzień: ", rate)) return;
    if (type == 1) {
        std::string source;
        double weight = 0.0;
        bool inspection = false;
        if (!readLine("Źródło zasilania (spalinowe/elektryczne): ", source) ||
            !readNumber("Waga w kg: ", weight) ||
            !readYesNo("Czy wymaga przeglądu? (tak/nie): ", inspection)) return;
        FileManager::addAsset(assets_, std::make_unique<PowerTool>(
            id, name, rate, source, weight, inspection));
    } else {
        std::string processor, os;
        int ram = 0, storage = 0;
        if (!readLine("Procesor: ", processor) || !readNumber("RAM w GB: ", ram) ||
            !readNumber("Dysk w GB: ", storage) || !readLine("System operacyjny: ", os)) return;
        FileManager::addAsset(assets_, std::make_unique<ITEquipment>(
            id, name, rate, processor, ram, storage, os));
    }
    std::cout << "Dodano sprzęt. Użyj opcji zapisu, aby utrwalić zmiany.\n\n";
}

void Menu::editAsset() {
    std::string id, name;
    double rate = 0.0;
    if (!readLine("ID sprzętu do edycji: ", id)) return;
    Asset* current = FileManager::findAsset(assets_, id);
    if (current == nullptr) {
        std::cout << "Nie znaleziono sprzętu.\n\n";
        return;
    }
    if (!readLine("Nowa nazwa: ", name) || !readNumber("Nowa stawka za dzien: ", rate)) return;

    std::unique_ptr<Asset> replacement;
    if (auto* tool = dynamic_cast<PowerTool*>(current)) {
        std::string source;
        double weight = 0.0;
        bool inspection = false;
        if (!readLine("Źródło zasilania (spalinowe/elektryczne): ", source) ||
            !readNumber("Waga w kg: ", weight) ||
            !readYesNo("Czy wymaga przeglądu? (tak/nie): ", inspection)) return;
        replacement = std::make_unique<PowerTool>(
            id, name, rate, source, weight, inspection, current->getIsAvailable());
    } else if (dynamic_cast<ITEquipment*>(current) != nullptr) {
        std::string processor, os;
        int ram = 0, storage = 0;
        if (!readLine("Procesor: ", processor) || !readNumber("RAM w GB: ", ram) ||
            !readNumber("Dysk w GB: ", storage) || !readLine("System operacyjny: ", os)) return;
        replacement = std::make_unique<ITEquipment>(
            id, name, rate, processor, ram, storage, os, current->getIsAvailable());
    }
    if (FileManager::updateAsset(assets_, id, std::move(replacement)))
        std::cout << "Zmieniono sprzęt. Użyj opcji zapisu, aby utrwalić zmiany.\n\n";
}

void Menu::deleteAsset() {
    std::string id;
    if (!readLine("ID sprzętu do usunięcia: ", id)) return;
    const auto result = FileManager::removeAsset(assets_, id);
    if (result == FileManager::RemoveAssetResult::Removed)
        std::cout << "Usunięto sprzęt. Użyj opcji zapisu, aby utrwalić zmiany.\n\n";
    else if (result == FileManager::RemoveAssetResult::CurrentlyRented)
        std::cout << "Nie można usunąć wypożyczonego sprzętu.\n\n";
    else
        std::cout << "Nie znaleziono sprzętu.\n\n";
}

void Menu::addClient() {
    std::string id, name, contact;
    if (!readLine("ID klienta: ", id) || !readLine("Imię i nazwisko: ", name) ||
        !readLine("Kontakt: ", contact)) return;
    printResult(rentalManager_.addClient(Client(id, name, contact)));
}

void Menu::editClient() {
    std::string id, name, contact;
    if (!readLine("ID klienta do edycji: ", id) || !readLine("Nowe imię i nazwisko: ", name) ||
        !readLine("Nowy kontakt: ", contact)) return;
    printResult(rentalManager_.updateClient(id, name, contact));
}

void Menu::deleteClient() {
    std::string id;
    if (!readLine("ID klienta do usunięcia: ", id)) return;
    printResult(rentalManager_.removeClient(id));
}

void Menu::createRental() {
    std::string rentalId, assetId, clientId, date;
    int days = 0;
    if (!readLine("ID wypożyczenia: ", rentalId) || !readLine("ID sprzętu: ", assetId) ||
        !readLine("ID klienta: ", clientId) || !readLine("Data (np. 2026-12-14): ", date) ||
        !readNumber("Planowana liczba dni: ", days)) return;
    printResult(rentalManager_.rentAsset(rentalId, assetId, clientId, date, days));
}

void Menu::editRental() {
    std::string rentalId, date;
    if (!readLine("ID wypożyczenia do edycji: ", rentalId)) return;
    for (const auto& rental : rentalManager_.getActiveRentals()) {
        if (rental.rentalId == rentalId) {
            int days = 0;
            if (!readLine("Nowa data wypożyczenia: ", date) ||
                !readNumber("Nowa planowana liczba dni: ", days)) return;
            printResult(rentalManager_.updateActiveRental(rentalId, date, days));
            return;
        }
    }

    double cost = 0.0;
    std::string status;
    if (!readLine("Nowa data wpisu: ", date) || !readNumber("Poprawiony koszt: ", cost) ||
        !readLine("Nowy status: ", status)) return;
    printResult(rentalManager_.correctHistoryRecord(rentalId, date, cost, status));
}

void Menu::returnRental() {
    std::string rentalId, date;
    int actualDays = 0;
    if (!readLine("ID wypożyczenia do zwrotu: ", rentalId) ||
        !readLine("Data zwrotu (np. 2026-12-14): ", date) ||
        !readNumber("Rzeczywista liczba dni: ", actualDays)) return;
    printResult(rentalManager_.returnAsset(rentalId, date, actualDays));
}

void Menu::deleteRental() {
    std::string rentalId;
    if (!readLine("ID wypożyczenia do usunięcia: ", rentalId)) return;
    printResult(rentalManager_.deleteRentalRecord(rentalId));
}

void Menu::run() {
    bool running = true;
    while (running) {
        std::cout << "=== RENTTECH ===\n1. Zarządzaj sprzętem\n2. Zarządzaj klientami\n"
                     "3. Zarządzaj wypożyczeniami\n4. Zapisz dane\n5. Generuj raport\n0. Zapisz i zakończ\n";
        int choice = -1;
        if (!readChoice("Wybor: ", choice)) {
            try { save(); }
            catch (const std::exception& error) {
                std::cerr << "Błąd zapisu przy zakończeniu: " << error.what() << '\n';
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
                default: std::cout << "Nie ma takiej opcji. Spróbuj ponownie.\n\n";
            }
        } catch (const std::exception& error) {
                std::cerr << "Błąd: " << error.what() << "\n\n";
        }
    }
}
