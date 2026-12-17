# HWID Inspector & Simulator

Bezpieczny projekt C++17 dla Windows 10/11. Odczytuje podstawowe informacje systemowe przez WMI i generuje wyłącznie fikcyjne identyfikatory testowe.

## Wymagania
- Windows 10/11
- Visual Studio 2022 z workloadem **Desktop development with C++**
- CMake 3.20+

## Budowanie
W katalogu projektu:
```powershell
cmake -S . -B build
cmake --build build --config Release
```
Plik wykonywalny znajdziesz w `build/Release/HWIDInspector.exe` (lub `build/HWIDInspector.exe`, zależnie od generatora).

## Zakres
- UUID komputera (Win32_ComputerSystemProduct.UUID)
- producent i model komputera
- producent, wersja i data BIOS-u
- model i rozmiar dysków (bez odczytywania numerów seryjnych)
- generowanie fikcyjnego ID testowego
- eksport raportu tekstowego

Program nie zmienia identyfikatorów systemowych, nie instaluje sterowników i nie obchodzi Easy Anti-Cheat.


## Automatyczne budowanie EXE przez GitHub Actions
1. Utwórz puste repozytorium na GitHubie.
2. Wgraj do niego wszystkie pliki z tego projektu, razem z ukrytym folderem `.github`.
3. Otwórz zakładkę **Actions** i wybierz workflow **Build Windows EXE**.
4. Kliknij **Run workflow** (lub poczekaj na build po pushu).
5. Po zakończeniu otwórz zakończony run i pobierz artifact `HWIDInspector-Windows-x64`.
6. W ZIP-ie z artifactem znajdziesz `HWIDInspector.exe`.

Workflow kompiluje projekt na maszynie Windows GitHub Actions; samo repozytorium nie zawiera gotowego EXE.
