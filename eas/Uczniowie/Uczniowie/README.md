# SzkolaWPF

Aplikacja desktopowa stworzona w technologii **WPF (C#)** służąca do wczytywania, grupowania, sortowania oraz wyświetlania listy uczniów w podziale na klasy.

## Funkcjonalności

* **Automatyczny odczyt z pliku** – wczytywanie danych uczniów z pliku tekstowego `a.txt` przy starcie programu.
* **Grupowanie po klasach** – automatyczne tworzenie zakładek (`TabItem`) dla każdej unikalnej klasy znalezionej w pliku.
* **Prezentacja w tabeli** – wyświetlanie listy uczniów w kontrolce `DataGrid` (w trybie tylko do odczytu) z automatycznie generowanymi kolumnami.
* **Sortowanie danych** – alfabetyczne sortowanie uczniów według nazwiska wewnątrz każdej klasy oraz sortowanie samych zakładek według nazwy klasy.

## Struktura projektu

Kod aplikacji podzielony jest na następujące klasy:

* **`Uczen`** – model reprezentujący pojedynczego ucznia (`Imie`, `Nazwisko`, `Klasa`, `Numer`).
* **`Grupa`** – reprezentuje pojedynczą klasę szkolną wraz z przypisaną do niej listą uczniów.
* **`Szkola`** – główna klasa logiki biznesowej odpowiedzialna za parsowanie pliku (`Wczytaj`), sortowanie (`Sortuj`) oraz pobieranie pełnej listy uczniów (`PobierzUczniow`).
* **`MainWindow`** – warstwa interfejsu użytkownika (UI) zarządzająca dynamicznym generowaniem zakładek i tabel oraz obsługą zdarzeń.

## Wymagania i uruchomienie

### Wymagania
* System operacyjny Windows
* Środowisko .NET (WPF) / Visual Studio 2022 lub nowsze

### Przygotowanie pliku z danymi
Aplikacja wymaga pliku o nazwie **`a.txt`** umieszczonego w głównym katalogu wykonywalnym programu (np. `bin\Debug\netX.0-windows\`).

Każdy wiersz w pliku powinien zawierać 4 wartości oddzielone spacją lub tabulatorem w formacie:
```text
Imie Nazwisko Klasa Numer
```

**Przykładowa zawartość pliku `a.txt`:**
```text
Jan Kowalski 3A 12
Anna Nowak 3B 5
Piotr Zieliński 3A 24
Maria Wiśniewska 1C 18
```

### Uruchomienie
1. Sklonuj repozytorium lub otwórz plik rozwiązania (`.sln`) w Visual Studio.
2. Upewnij się, że plik `a.txt` znajduje się w folderze wyjściowym projektu (lub ustaw jego właściwość *Copy to Output Directory* na *Copy always*).
3. Zbuduj i uruchom projekt (`F5`).
