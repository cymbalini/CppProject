#include "ReportGenerator.hpp"

#include <ctime>
#include <fstream>
#include <iomanip>
#include <ios>

void ReportGenerator::generate(const std::vector<std::unique_ptr<Asset>>& assets,
                               const std::vector<std::string>& clients,
                               const std::string& outputFile) {
    std::ofstream out(outputFile);
    if (!out) throw std::ios::failure("Nie mozna utworzyc raportu: " + outputFile);

    const std::time_t now = std::time(nullptr);
    std::tm localTime{};
    if (const std::tm* value = std::localtime(&now)) localTime = *value;

    std::size_t available = 0;
    std::size_t rented = 0;
    double dailyRates = 0.0;
    for (const auto& asset : assets) {
        if (!asset) continue;
        asset->getIsAvailable() ? ++available : ++rented;
        dailyRates += asset->getDailyRate();
    }

    out << "RAPORT OPERACYJNY RENTTECH\n"
        << "Data: " << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S") << "\n\n"
        << "PODSUMOWANIE\n"
        << "Liczba zasobow: " << assets.size() << '\n'
        << "Dostepne: " << available << '\n'
        << "Wypozyczone: " << rented << '\n'
        << "Liczba zapisanych klientow: " << clients.size() << '\n'
        << "Suma stawek dobowych calego sprzetu: " << std::fixed << std::setprecision(2)
        << dailyRates << " PLN\n"
        << "Przychod z zakonczonych wypozyczen: brak danych o historii wypozyczen.\n\n"
        << "SPRZET\n"
        << std::left << std::setw(14) << "ID" << std::setw(28) << "Nazwa"
        << std::setw(14) << "Stawka/doba" << "Status\n"
        << std::string(72, '-') << '\n';
    for (const auto& asset : assets) {
        if (!asset) continue;
        out << std::left << std::setw(14) << asset->getId().substr(0, 13)
            << std::setw(28) << asset->getName().substr(0, 27)
            << std::setw(14) << std::fixed << std::setprecision(2) << asset->getDailyRate()
            << (asset->getIsAvailable() ? "Dostepny" : "Wypozyczony") << '\n';
    }
    out.flush();
    if (!out) throw std::ios::failure("Blad zapisu raportu: " + outputFile);
}
