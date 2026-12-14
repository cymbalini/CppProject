# Sprawozdanie techniczne — RentTech

## Cel i architektura

RentTech ma obslugiwac wypozyczalnie narzedzi i sprzetu IT. Projekt dzieli sie na
warstwe danych (`Asset`, klasy pochodne i `FileManager`), logike biznesowa
(`Client`, `RentalManager`) oraz prezentacje (`Menu`, `ReportGenerator`). W tej
wersji repozytorium dostepne sa klasy aktywow i obsluga tekstowych plikow.
Interfejs prezentacji korzysta bezposrednio z `FileManager`; integracja z
`Client` i `RentalManager` wymaga dolaczenia tych klas.

## Pojecia obiektowe

`Asset` jest klasa abstrakcyjna: deklaruje wspolny stan sprzetu i metody czysto
wirtualne `calculateRentalCost`, `serialize` oraz `deserialize`. `PowerTool` i
`ITEquipment` dziedzicza po niej i dostarczaja wlasne implementacje. Wektor
`std::unique_ptr<Asset>` pozwala przechowywac rozne typy w jednej kolekcji,
a wywolania metod przez wskaznik bazowy wykorzystuja polimorfizm.

Klasa wewnetrzna `HistoryRecord` w `Client` jest przewidziana do opisu zdarzen
historii konkretnego klienta. W obecnym checkoutcie `Client` jeszcze nie ma,
wiec menu wyswietla surowe rekordy z pliku klientow.

## Interfejs i raport

Menu jest petla tekstowa. Obsluguje bledny format wyboru, nieznana opcje,
wyswietlanie zasobow i klientow, zapis oraz generowanie raportu operacyjnego.
Tabela pokazuje identyfikator, nazwe, stawke dobowa i dostepnosc.

Raport dzienny zapisuje sie jako `reports/raport_RRRR-MM-DD.txt`. Zawiera
podsumowanie ilosci sprzetu, dostepnosci, liczby klientow, sume stawek dobowych
oraz liste zasobow. Poniewaz obecna warstwa danych nie udostepnia historii
wypozyczen, raport jawnie oznacza przychod z zakonczonych wypozyczen jako brak
danych; nie przedstawia stawki dobowej jako rzeczywistego przychodu.

## Uruchomienie i demonstracja

Projekt buduje sie w standardzie C++17 przez CMake. Uruchomienie z katalogu
glownego zapewnia dostep do `data/assets.txt` i `data/clients.txt`. Przykladowy
scenariusz demonstracji: uruchomic program, wyswietlic zasoby, wyswietlic
klientow, wygenerowac raport i sprawdzic jego plik w katalogu `reports/`.

Zrzuty ekranu nalezy dolaczyc po uruchomieniu aplikacji w docelowym srodowisku;
nie sa dolaczone do tego repozytorium.

## Wnioski i ograniczenia

Warstwa prezentacji jest oddzielona od szczegolow klas pochodnych i korzysta z
interfejsu bazowego `Asset`. Mozna ja rozbudowac o operacje wypozyczenia/zwrotu
po podlaczeniu `RentalManager`. Pelne zestawienie przychodow wymaga przekazania
historii zakonczonych wypozyczen do `ReportGenerator`.
