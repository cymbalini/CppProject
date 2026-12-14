# Sprawozdanie techniczne — RentTech

> **Szablon do uzupełnienia przed oddaniem.** Uzupełnij pola w nawiasach
kwadratowych, wklej krótkie fragmenty z finalnej wersji kodu i dodaj własne
zrzuty ekranu. Usuń tę notatkę oraz przykładowe instrukcje po uzupełnieniu.

## Strona tytułowa

**Temat:** System Zarządzania Wypożyczalnią Sprzętu Technicznego i IT (RentTech)<br>
**Przedmiot / grupa:** [nazwa przedmiotu i grupa]<br>
**Autorzy:** [imię i nazwisko osoby 1], [imię i nazwisko osoby 2], [imię i nazwisko osoby 3]<br>
**Prowadzący:** [imię i nazwisko]<br>
**Data:** [data]

## 1. Cel projektu

Celem projektu jest przygotowanie konsolowego systemu do zarządzania wypożyczalnią
narzędzi technicznych i sprzętu IT. Dane są przechowywane w plikach tekstowych.
Program ma umożliwiać pełne operacje CRUD (dodawanie, odczyt, edycję i usuwanie)
sprzętu, klientów i wypożyczeń, zapisywać zmiany oraz generować raport tekstowy.

**Zakres zrealizowany:** [opisz, które funkcje działają w oddanej wersji]<br>
**Wymagania uruchomieniowe:** [kompilator, standard C++, CMake, inne]

## 2. Wstęp teoretyczny — programowanie obiektowe

### 2.1 Dziedziczenie

Dziedziczenie pozwala budować klasy pochodne na bazie klasy ogólnej. Klasa bazowa
`Asset` zawiera wspólne cechy sprzętu, a `PowerTool` i `ITEquipment` rozszerzają ją
o dane właściwe dla narzędzi i urządzeń IT.

### 2.2 Klasa abstrakcyjna

Klasa abstrakcyjna opisuje wspólny interfejs i nie jest tworzona bezpośrednio.
`Asset` jest abstrakcyjna dzięki metodom czysto wirtualnym, takim jak
`calculateRentalCost`, `serialize` i `deserialize`. Konkretne klasy pochodne
implementują te metody.

### 2.3 Polimorfizm

Polimorfizm umożliwia wywołanie implementacji odpowiedniej dla rzeczywistego typu
obiektu za pośrednictwem interfejsu klasy bazowej. Kolekcja
`std::vector<std::unique_ptr<Asset>>` może przechowywać różne typy sprzętu,
a wywołanie `calculateRentalCost` lub `serialize` wybiera implementację klasy
pochodnej.

### 2.4 Klasy wewnętrzne

Klasa wewnętrzna jest zdefiniowana wewnątrz innej klasy i może reprezentować
element ściśle związany z jej właścicielem. W projekcie `Client::HistoryRecord`
opisuje pojedyncze zdarzenie historii klienta, na przykład wypożyczenie lub
zwrot, jego datę, koszt i status.

## 3. Architektura i implementacja

Opisz odpowiedzialność każdego modułu oraz przepływ danych między menu, logiką
biznesową i plikami. Uzupełnij poniższą tabelę po zakończeniu integracji.

| Moduł | Odpowiedzialność | Pliki danych / współpraca |
|---|---|---|
| `Asset`, `PowerTool`, `ITEquipment` | [wspólne i szczegółowe dane sprzętu] | `assets.txt` |
| `Client`, `HistoryRecord` | [dane klienta i historia] | `clients.txt` |
| `RentalManager` | [reguły wypożyczenia, zwrotu i kosztów] | `rentals.txt` |
| `FileManager` | [odczyt i zapis plików] | pliki tekstowe w `data/` |
| `Menu` | [nawigacja, walidacja wejścia i CRUD] | wywołania warstwy logiki |
| `ReportGenerator` | [tworzenie raportu stanu i kosztów] | pliki w `reports/` |

### 3.1 Przykładowy fragment kodu — polimorfizm

Wklej krótki fragment z aktualnej implementacji, który pokazuje kolekcję
polimorficzną i wywołanie metody wirtualnej:

```cpp
// Wklej fragment z finalnego kodu projektu.
```

### 3.2 Przykładowy fragment kodu — CRUD i trwałość danych

Wklej fragment pokazujący wybraną operację CRUD oraz zapis zmian do pliku:

```cpp
// Wklej fragment z finalnej implementacji Menu / RentalManager / FileManager.
```

### 3.3 Walidacja i obsługa błędów

Opisz walidację danych wejściowych, sprawdzanie dostępności sprzętu, poprawności
identyfikatorów i liczb oraz reakcję programu na błędy odczytu i zapisu plików:

[uzupełnij opis na podstawie gotowego kodu]

## 4. Przykłady działania

Do każdego przykładu dodaj krótki opis kroków, danych wejściowych i wyniku.
Zrzuty powinny pochodzić z uruchomionej wersji programu.

### 4.1 Przeglądanie danych

**Kroki:** [np. wybór listy sprzętu i klientów]<br>
**Oczekiwany rezultat:** [opis tabel i widocznych pól]

![Zrzut ekranu: przeglądanie sprzętu i klientów](screenshots/przegladanie.png)

> Zapisz zrzut pod ścieżką `docs/screenshots/przegladanie.png` albo zmień ścieżkę
> obrazu powyżej.

### 4.2 Dodawanie, edycja i usuwanie

Opisz wykonane operacje, identyfikatory rekordów i potwierdź, że zmiany zostały
zapisane w odpowiednich plikach.

![Zrzut ekranu: operacje CRUD](screenshots/crud.png)

### 4.3 Wypożyczenie i zwrot

Opisz przypadek poprawnego wypożyczenia, walidację niedostępnego sprzętu,
rejestrację zwrotu i sposób wyliczenia kosztu lub kary.

![Zrzut ekranu: wypożyczenie i zwrot](screenshots/wypozyczenie-zwrot.png)

### 4.4 Raport

Podaj nazwę wygenerowanego pliku i opisz, jakie podsumowania zawiera: asortyment,
klientów, wypożyczenia i koszty.

![Zrzut ekranu: wygenerowany raport](screenshots/raport.png)

## 5. Uruchomienie

Projekt jest konfigurowany przez CMake i wymaga standardu C++17. Z katalogu
głównego repozytorium wykonaj:

```sh
cmake -S . -B build
cmake --build build
./build/cppProject
```

Na Windows uruchom plik wykonywalny utworzony przez generator CMake, nadal z
katalogu projektu, aby ścieżki `data/` i `reports/` były dostępne.

## 6. Wnioski

Napisz, czego nauczyła realizacja projektu, jak zastosowano dziedziczenie,
polimorfizm, klasy abstrakcyjne i wewnętrzne oraz które elementy były najbardziej
przydatne. Wymień znane ograniczenia i możliwe dalsze rozszerzenia.

[uzupełnij wnioski zespołu]

## 7. Podział pracy

- **Osoba 1 — [imię i nazwisko]:** [hierarchia sprzętu, pliki, `FileManager`]
- **Osoba 2 — [imię i nazwisko]:** [klienci, historia i `RentalManager`]
- **Osoba 3 — [imię i nazwisko]:** [CLI, raporty i skład sprawozdania]
