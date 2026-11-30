# RentTech

Konsolowy system zarzadzania wypozyczalnia sprzetu technicznego i IT.

## Budowanie i uruchomienie

Projekt wymaga CMake 3.16+ oraz kompilatora z obsluga C++17.

```sh
cmake -S . -B build
cmake --build build
./build/cppProject
```

Program nalezy uruchomic z katalogu glownego projektu, aby znalazl pliki w `data/`.
Menu pozwala wyswietlic sprzet i klientow, zapisac dane oraz utworzyc raport w `reports/`.

## Format danych

Sprzet jest przechowywany w `data/assets.txt` jako rekordy tekstowe rozpoznawane
przez `FileManager`. Klienci pozostaja tekstowymi rekordami do czasu podlaczenia
warstwy `Client` i `RentalManager`.

## Architektura i sprawozdanie techniczne

Opis warstw, zastosowanych pojec obiektowych, ograniczen raportu oraz scenariusza
demonstracji znajduje sie w [docs/sprawozdanie.md](docs/sprawozdanie.md).
