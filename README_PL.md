# Windows Low-Level Keyboard Hook Demo (`WH_KEYBOARD_LL`)

**Uwaga:** Ten projekt został stworzony wyłącznie do celów edukacyjnych oraz lokalnych testów, aby zademonstrować działanie niskopoziomowych haków systemowych Windows API, pętli komunikatów Win32 oraz mapowania układów klawiatury. Uruchamianie oprogramowania monitorującego zdarzenia wejścia bez wyraźnej zgody właściciela systemu jest nielegalne i narusza przepisy o ochronie prywatności.

English documentation is available in [README.md](README.md).

## Opis projektu

Lekka aplikacja w języku C++ demonstrująca obsługę niskopoziomowych zdarzeń klawiatury w systemie Windows za pomocą natywnego WinAPI (`SetWindowsHookExW` z flagą `WH_KEYBOARD_LL`). Program działa w widocznym oknie konsoli, zapisuje tytuł aktywnego okna wraz ze zdekodowanymi znakami w kodowaniu UTF-8 do lokalnego pliku `input_events.log` i zwalnia hak systemowy po naciśnięciu `Ctrl+C`.

## Wykorzystane mechanizmy WinAPI

- **Rejestracja haka niskopoziomowego (`SetWindowsHookExW` / `UnhookWindowsHookEx`):** Instaluje globalną funkcję zwrotną `WH_KEYBOARD_LL` (`KeyboardProc`) w dedykowanym wątku roboczym (`CreateThread`).
- **Pętla komunikatów Win32 (`GetMessageW` / `TranslateMessage` / `DispatchMessageW`):** Obsługuje dostarczanie zdarzeń do haka i kończy działanie po odebraniu komunikatu `WM_QUIT`.
- **Mapowanie układu klawiatury i Unicode (`ToUnicodeEx` / `MapVirtualKeyW`):** Tłumaczy kody klawiszy wirtualnych (`vkCode`) na znaki UTF-8 z uwzględnieniem aktywnego układu klawiatury oraz stanu klawiszy modyfikujących (`GetKeyboardState`).
- **Kontekst aktywnego okna (`GetForegroundWindow` / `GetWindowTextA`):** Pobiera tytuł okna znajdującego się aktualnie na pierwszym planie.
- **Bezpieczne zamykanie (`SetConsoleCtrlHandler` / `PostThreadMessageW`):** Przechwytuje zdarzenia `CTRL_C_EVENT` / `CTRL_CLOSE_EVENT` i wysyła `WM_QUIT` do wątku haka, gwarantując wywołanie `UnhookWindowsHookEx` i zamknięcie strumienia pliku.

## Struktura projektu

    winapi-keyboard-hook/
    ├── keyboard_hook.h     # Deklaracje funkcji i sygnatury callbacków WinAPI
    ├── keyboard_hook.cpp   # Logika haka WH_KEYBOARD_LL, tłumaczenie klawiszy i logowanie UTF-8
    ├── main.cpp            # Punkt wejścia, zarządzanie wątkiem i obsługa Ctrl+C
    ├── README.md           
    └── README_PL.md        

## Kompilacja i uruchomienie

### Opcja 1: Visual Studio (MSVC)
1. Otwórz projekt w Visual Studio (`x64` Debug lub Release).
2. Zbuduj (`Ctrl+Shift+B`) i uruchom (`Ctrl+F5`).
3. Naciśnij `Ctrl+C` w oknie konsoli, aby odpiąć hak i zamknąć program.

### Opcja 2: MinGW-w64 (`g++`)

    g++ -std=c++17 -O2 main.cpp keyboard_hook.cpp -o winapi-keyboard-hook.exe -luser32
    ./winapi-keyboard-hook.exe

Zdarzenia są zapisywane lokalnie do pliku `input_events.log` w katalogu roboczym (ignorowanego w Git przez `.gitignore`)