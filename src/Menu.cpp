#include "Menu.hpp"

#include "FileManager.hpp"
#include "ReportGenerator.hpp"

#include <filesystem>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

namespace {
std::string resolveProjectPath(const std::string& path) {
    std::filesystem::path filePath(path);
    if (filePath.is_absolute()) return filePath.string();

    std::filesystem::path directory = std::filesystem::current_path();
    while (!std::filesystem::exists(directory / "data") &&
           directory.has_parent_path() && directory != directory.root_path()) {
        directory = directory.parent_path();
    }
    return (directory / filePath).string();
}
}

Menu::Menu(std::string assetsFile, std::string clientsFile, std::string reportsDirectory)
    : assetsFile_(resolveProjectPath(assetsFile)),
      clientsFile_(resolveProjectPath(clientsFile)),
      reportsDirectory_(resolveProjectPath(reportsDirectory)) {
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
    std::cout << '\n';
}

void Menu::showClients() const {
    std::cout << "\nKlienci (" << clients_.size() << "):\n";
    if (clients_.empty()) std::cout << "Brak zapisanych klientow.\n";
    for (std::size_t i = 0; i < clients_.size(); ++i)
        std::cout << i + 1 << ". " << clients_[i] << '\n';
    std::cout << '\n';
}

void Menu::save() {
    FileManager::saveAssets(assetsFile_, assets_);
    FileManager::saveClients(clientsFile_, clients_);
    std::cout << "Zapisano dane.\n";
}

void Menu::createReport() const {
    std::filesystem::create_directories(reportsDirectory_);
    const auto date = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::tm local{};
    if (const std::tm* value = std::localtime(&date)) local = *value;
    char fileName[32]{};
    std::strftime(fileName, sizeof(fileName), "raport_%Y-%m-%d.txt", &local);
    const std::string path = (std::filesystem::path(reportsDirectory_) / fileName).string();
    ReportGenerator::generate(assets_, clients_, path);
    std::cout << "Raport zapisano w: " << path << '\n';
}

void Menu::run() {
    bool running = true;
    while (running) {
        std::cout << "=== RentTech ===\n"
                  << "1. Wyswietl sprzet\n"
                  << "2. Wyswietl klientow\n"
                  << "3. Zapisz dane\n"
                  << "4. Wygeneruj raport\n"
                  << "0. Zapisz i zakoncz\n"
                  << "Wybor: ";
        int choice = -1;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                try { save(); }
                catch (const std::exception& error) {
                    std::cerr << "Blad zapisu przy zakonczeniu: " << error.what() << '\n';
                }
                break;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Podaj numer opcji.\n\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        try {
            switch (choice) {
                case 1: showAssets(); break;
                case 2: showClients(); break;
                case 3: save(); break;
                case 4: createReport(); break;
                case 0: save(); running = false; break;
                default: std::cout << "Nie ma takiej opcji. Sprobuj ponownie.\n\n";
            }
        } catch (const std::exception& error) {
            std::cerr << "Blad: " << error.what() << "\n\n";
        }
    }
}
