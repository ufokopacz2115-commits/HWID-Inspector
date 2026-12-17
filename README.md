# HWID Inspector & Simulator

Projekt C++17 dla Windows 10/11. Program odczytuje wybrane informacje sprzętowe przez WMI i generuje fikcyjne identyfikatory testowe.

## Ważne: poprawna struktura repozytorium

Po rozpakowaniu ZIP-a zachowaj foldery. Repozytorium na GitHubie ma mieć dokładnie taką strukturę:

```text
HWID-Inspector/
├── .github/
│   └── workflows/
│       └── build.yml
├── src/
│   ├── gui.cpp
│   ├── gui.h
│   ├── hwid.cpp
│   ├── hwid.h
│   └── main.cpp
├── .gitignore
├── CMakeLists.txt
└── README.md
```

Nie wrzucaj samego ZIP-a do repozytorium. Nie przenoś plików z `src` ani `build.yml` do głównego folderu.

## Najprostsze wgranie przez GitHub Desktop

1. Rozpakuj całe archiwum na komputerze.
2. Zainstaluj GitHub Desktop: https://desktop.github.com/
3. W GitHub Desktop wybierz **File → Clone repository** i sklonuj swoje repozytorium `HWID-Inspector`.
4. Otwórz folder lokalnego repozytorium przez **Repository → Show in Explorer**.
5. Skopiuj do niego zawartość rozpakowanego folderu projektu, zachowując foldery `.github` i `src`. Jeśli Windows zapyta o połączenie folderów, wybierz połączenie.
6. Wróć do GitHub Desktop, wpisz opis, np. `Add project files`, kliknij **Commit to main**, a następnie **Push origin**.

## Automatyczne budowanie EXE

Po wypchnięciu plików:
1. Otwórz repozytorium na GitHubie.
2. Wejdź w **Actions**.
3. Wybierz **Build Windows EXE**.
4. Po zakończeniu zadania otwórz jego wynik i pobierz artifact `HWIDInspector-Windows-x64`.
5. W pobranym archiwum znajdziesz `HWIDInspector.exe`.

Workflow buduje aplikację na maszynie Windows GitHub Actions. Gotowy EXE nie jest dołączony do źródłowego ZIP-a.

## Wymagania do budowania lokalnego

- Windows 10/11
- Visual Studio 2022 z komponentem Desktop development with C++
- CMake 3.20+

Polecenia:

```powershell
cmake -S . -B build
cmake --build build --config Release
```

## Zakres i ograniczenia

- odczyt UUID komputera, producenta i modelu;
- odczyt wybranych informacji BIOS;
- lista modeli i rozmiarów dysków (bez numerów seryjnych);
- generowanie fikcyjnego ID testowego;
- eksport raportu tekstowego.

Program działa w trybie odczytu i symulacji. Nie zmienia rzeczywistych identyfikatorów sprzętowych, nie instaluje sterowników i nie obchodzi Easy Anti-Cheat.
