#include "Menu.hpp"

#include <exception>
#include <iostream>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    // Konsola Windows ma czytać i wyświetlać tekst UTF-8.
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    try {
        // Uruchamiaj program z katalogu projektu, gdzie znajdują się data/ i reports/.
        Menu menu("data/assets.txt", "data/clients.txt", "reports");
        menu.run();
    } catch (const std::exception& error) {
        std::cerr << "Nie udało się uruchomić RentTech: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
