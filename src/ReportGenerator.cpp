#include "ReportGenerator.hpp"

#include <ctime>
#include <fstream>
#include <iomanip>
#include <ios>

void ReportGenerator::generate(const ReportData& data, const std::string& outputFile) {
    std::ofstream out(outputFile);
    if (!out) throw std::ios::failure("Nie można utworzyć raportu: " + outputFile);

    const std::time_t now = std::time(nullptr);
    std::tm localTime{};
    if (const std::tm* value = std::localtime(&now)) localTime = *value;

    std::size_t available = 0;
    std::size_t rented = 0;
    double dailyRates = 0.0;
    for (const auto& asset : data.assets) {
        if (!asset) continue;
        asset->getIsAvailable() ? ++available : ++rented;
        dailyRates += asset->getDailyRate();
    }

    out << "RAPORT OPERACYJNY RENTTECH\n"
        << "Data: " << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S") << "\n\n"
        << "PODSUMOWANIE\n"
        << "Liczba zasobów: " << data.assets.size() << '\n'
        << "Dostępne: " << available << '\n'
        << "Wypożyczone: " << rented << '\n'
        << "Liczba zapisanych klientów: " << data.clients.size() << '\n'
        << "Suma stawek dobowych całego sprzętu: " << std::fixed << std::setprecision(2)
        << dailyRates << " PLN\n"
        << "Przychód z wypożyczeń: ";
    if (data.totalRevenue) out << std::fixed << std::setprecision(2) << *data.totalRevenue << " PLN\n";
    else out << "brak zakończonych wypożyczeń\n";
    out << "\n"
        << "SPRZĘT\n"
        << std::left << std::setw(14) << "ID" << std::setw(28) << "Nazwa"
        << std::setw(14) << "Stawka/doba" << "Status\n"
        << std::string(72, '-') << '\n';
    for (const auto& asset : data.assets) {
        if (!asset) continue;
        out << std::left << std::setw(14) << asset->getId().substr(0, 13)
            << std::setw(28) << asset->getName().substr(0, 27)
            << std::setw(14) << std::fixed << std::setprecision(2) << asset->getDailyRate()
            << (asset->getIsAvailable() ? "Dostępny" : "Wypożyczony") << '\n';
    }
    out << "\nKLIENCI\n";
    for (const auto& client : data.clients) out << "- " << client << '\n';
    out << "\nWYPOŻYCZENIA\n";
    if (data.rentals.empty()) out << "Brak zarejestrowanych wypożyczeń.\n";
    for (const auto& rental : data.rentals) out << "- " << rental << '\n';
    out.flush();
    if (!out) throw std::ios::failure("Błąd zapisu raportu: " + outputFile);
}
