
#include "Menu.hpp"

#include <exception>
#include <iostream>

int main() {
    try {
        Menu menu("data/assets.txt", "data/clients.txt", "reports");
        menu.run();
    } catch (const std::exception& error) {
        std::cerr << "Nie udalo sie uruchomic RentTech: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
