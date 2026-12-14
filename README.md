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
Menu zawiera podmenu CRUD dla sprzetu, klientow i wypozyczen. Operacje odczytu,
zapis oraz raport dzialaja na dostepnych klasach; mutacje CRUD sa oznaczone w kodzie
punktami integracji z `RentalManager`, ktore nalezy podpiac po dolaczeniu warstwy
Osoby 2. Raport obsluguje biezacy stan oraz sekcje wypozyczen i przychodu po
przekazaniu ich z logiki biznesowej.

## Format danych

Sprzet jest przechowywany w `data/assets.txt` jako rekordy tekstowe rozpoznawane
przez `FileManager`. Klienci pozostaja tekstowymi rekordami do czasu podlaczenia
warstwy `Client` i `RentalManager`. Obsluga `rentals.txt` wymaga dodania metod
odczytu i zapisu w `FileManager`.

## Architektura i sprawozdanie techniczne

Opis warstw, zastosowanych pojec obiektowych, ograniczen raportu oraz scenariusza
demonstracji znajduje sie w [docs/sprawozdanie.md](docs/sprawozdanie.md).
