# RentTech

Konsolowy system zarzadzania wypozyczalnia sprzetu technicznego i IT.

## Budowanie i uruchomienie

Projekt wymaga CMake 3.16+ oraz kompilatora z obsluga C++17.

```sh
cmake -S . -B build
cmake --build build
./build/cppProject
```

Menu zawiera podmenu CRUD dla sprzetu, klientow i wypozyczen. Dane sa zapisywane
po wybraniu opcji zapisu lub przy zamykaniu programu. Program szuka katalogu
projektu w biezacym katalogu i jego katalogach nadrzednych, wiec mozna go uruchomic
rowniez z katalogu kompilacji.

## Format danych

Sprzet jest przechowywany w `data/assets.txt`, klienci wraz z historia w
`data/clients.txt`, a aktywne wypozyczenia w `data/rentals.txt`. Kazdy plik ma
po jednym rekordzie na linie. `FileManager` odczytuje i zapisuje te rekordy.
Przykladowe dane zawieraja dziesiec pozycji sprzetu, pieciu klientow i dwa aktywne
wypozyczenia.

## Architektura i sprawozdanie techniczne

Opis warstw, zastosowanych pojec obiektowych, ograniczen raportu oraz scenariusza
demonstracji znajduje sie w [docs/sprawozdanie.md](docs/sprawozdanie.md).
