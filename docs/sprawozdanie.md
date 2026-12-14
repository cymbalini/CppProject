# Sprawozdanie techniczne — RentTech

## Strona tytułowa

**Temat:** System Zarządzania Wypożyczalnią Sprzętu Technicznego i IT (RentTech)<br>
**Przedmiot / grupa:** do wpisania przez zespół<br>
**Autorzy:** Krzysztof Nowak, Michał (nazwisko do uzupełnienia), Dawid Sałek<br>
**Prowadzący:** do wpisania przez zespół<br>
**Data:** 14 grudnia 2026 r.

## 1. Cel projektu

Celem projektu jest przygotowanie konsolowego programu do obsługi wypożyczalni
narzędzi technicznych i sprzętu IT. Program pozwala zarządzać sprzętem,
klientami i wypożyczeniami, zapisywać dane w plikach tekstowych oraz tworzyć
raport operacyjny.

W projekcie działają operacje dodawania, przeglądania, edycji i usuwania sprzętu,
klientów i rekordów wypożyczeń. Program sprawdza poprawność danych, dostępność
sprzętu i relacje między klientami, sprzętem a aktywnymi wypożyczeniami.

**Wymagania uruchomieniowe:** kompilator C++17, CMake 3.16 lub nowszy. Program
został skompilowany w środowisku MinGW używanym przez CLion.

## 2. Wstęp teoretyczny — programowanie obiektowe

### 2.1 Dziedziczenie i klasa abstrakcyjna

`Asset` jest klasą abstrakcyjną, która przechowuje wspólne dane sprzętu: ID,
nazwę, stawkę dzienną i dostępność. Nie można utworzyć obiektu samej klasy
`Asset`, ponieważ zawiera metody czysto wirtualne. `PowerTool` i `ITEquipment`
dziedziczą po `Asset` i dodają własne dane techniczne.

### 2.2 Polimorfizm

Kolekcja `std::vector<std::unique_ptr<Asset>>` przechowuje różne rodzaje sprzętu.
Wywołanie `calculateRentalCost`, `getDescription` lub `serialize` przez wskaźnik
do `Asset` wybiera implementację właściwą dla obiektu `PowerTool` albo
`ITEquipment`.

### 2.3 Klasa wewnętrzna

`Client::HistoryRecord` jest klasą zagnieżdżoną w `Client`. Przechowuje ID
wypożyczenia, ID sprzętu, datę, koszt i status pojedynczego wpisu historii.

## 3. Architektura i implementacja

| Moduł | Odpowiedzialność | Pliki danych / współpraca |
|---|---|---|
| `Asset`, `PowerTool`, `ITEquipment` | Wspólne i techniczne dane sprzętu, koszt najmu, opis i serializacja | `data/assets.txt` |
| `Client`, `HistoryRecord` | Dane klienta i historia jego operacji | `data/clients.txt` |
| `RentalManager` | Wypożyczenia, zwroty, kary, CRUD klientów i kontrola dostępności | Aktywne rekordy w `data/rentals.txt` |
| `FileManager` | Odczyt i zapis sprzętu, klientów i aktywnych wypożyczeń | Pliki tekstowe w `data/` |
| `Menu` | Konsolowe podmenu CRUD i pobieranie danych od użytkownika | Korzysta z `FileManager` i `RentalManager` |
| `ReportGenerator` | Zestawienie sprzętu, klientów, historii i przychodu | Raporty tekstowe w `reports/` |

### 3.1 Przykład polimorfizmu

Poniższy fragment pokazuje metodę wirtualną wywoływaną przez wskaźnik do klasy
bazowej. Konkretna implementacja zależy od typu obiektu:

```cpp
for (const auto& asset : assets) {
    if (asset) {
        std::cout << asset->getDescription() << '\n';
    }
}
```

### 3.2 Przykład CRUD i zapisu

Dodanie sprzętu korzysta z polimorficznej kolekcji. Zapis aktualnej kolekcji
wykonuje `FileManager`:

```cpp
FileManager::addAsset(assets,
    std::make_unique<PowerTool>("PT010", "Wiertarka", 40.0,
                                "elektryczne", 2.4, false));
FileManager::saveAssets("data/assets.txt", assets);
```

Usunięcie zwraca osobny wynik, gdy sprzęt nie istnieje albo jest aktualnie
wypożyczony. Edycja zastępuje obiekt o tym samym ID i zachowuje jego dostępność.

### 3.3 Walidacja i obsługa błędów

Program odrzuca puste identyfikatory i nazwy, niepoprawne stawki, parametry
techniczne spoza zakresu, powtórzone ID oraz nieprawidłowe rekordy w plikach.
Nie można wypożyczyć niedostępnego sprzętu ani usunąć sprzętu lub klienta
powiązanego z aktywnym wypożyczeniem. Błędy odczytu i zapisu są zgłaszane jako
wyjątki wejścia/wyjścia. Menu przechwytuje błędy operacji i pokazuje komunikat
użytkownikowi.

## 4. Przykładowe dane i scenariusze

Pliki startowe zawierają 10 pozycji sprzętu, 5 klientów i 2 aktywne wypożyczenia.
Aktywne rekordy to `R001` dla sprzętu `PT001` i klienta `C001` oraz `R002` dla
sprzętu `IT001` i klienta `C002`. Te dwa aktywa są oznaczone jako niedostępne.

Przykładowy przebieg prezentacji:

1. W menu wybierz zarządzanie sprzętem i wyświetl listę. Opis sprzętu pokazuje
   również pola techniczne klasy pochodnej.
2. Dodaj sprzęt, edytuj go i usuń. Spróbuj też usunąć pozycję wypożyczoną —
   program powinien odmówić.
3. Wyświetl klientów, dodaj klienta, zmień jego dane i usuń klienta bez aktywnego
   wypożyczenia.
4. Wyświetl historię, utwórz wypożyczenie i zwróć sprzęt. Koszt zwrotu zawiera
   stawkę za rzeczywisty czas oraz karę 10 PLN za każdy dzień opóźnienia.
5. Zapisz dane i wygeneruj raport w katalogu `reports/`.

Zrzuty ekranu z prezentacji należy dodać do `docs/screenshots/` po uruchomieniu
programu w środowisku zespołu. Nie zostały wygenerowane automatycznie.

## 5. Uruchomienie

Projekt wymaga CMake 3.16+ i standardu C++17. Z katalogu głównego repozytorium:

```sh
cmake -S . -B build
cmake --build build
./build/cppProject
```

Program odnajduje katalog projektu także po uruchomieniu z podkatalogu kompilacji.
W menu wybierz `Zapisz dane` lub `Zapisz i zakoncz`, aby utrwalić zmiany.

## 6. Wnioski

Projekt pokazuje użycie klas abstrakcyjnych, dziedziczenia i polimorfizmu w
programie konsolowym. Osobne klasy dla sprzętu, klientów, logiki wypożyczeń,
obsługi plików i menu ułatwiają podział pracy. Zapis tekstowy pozwala zachować
stan programu po jego zamknięciu. Dalszym rozszerzeniem może być dokładniejsze
sprawdzanie dat kalendarzowych i automatyczne testy operacji CRUD.

## 7. Podział pracy

- **Osoba 1 — Krzysztof Nowak:** hierarchia sprzętu, CRUD sprzętu i `FileManager`.
- **Osoba 2 — Michał (nazwisko do uzupełnienia):** klienci, historia i `RentalManager`.
- **Osoba 3 — Dawid Sałek:** menu konsolowe, raporty i sprawozdanie.
