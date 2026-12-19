# Galaxy Hunter — poprawki interfejsu

## Zmiany w tej rewizji

- Usunięto z interfejsu wyskakujące okno z trzema strefami.
- Klawiatura ekranowa jest stale widoczna; usunięto przełącznik SHOW/HIDE KEYBOARD.
- Usunięto z GUI kontrolki warstw `L1 ON`, `L2 ON`, `L3 ON`.
- Usunięto z GUI przyciski `VST` i selektory przypisania T1/T2/T3 należące do starego panelu warstw solowych.
- Zachowano wewnętrzne dane trzech warstw solowych i ich routing w procesorze.
- Podniesiono klawiaturę wizualnie przez przejście na niższy, skompresowany układ pionowy.
- Zmieniono początkowy rozmiar edytora z 960×416 na 960×291 px (wysokość mniejsza o ok. 30%, szerokość bez zmian).
- Ustawiono niezależne skalowanie osi X i Y, aby zachować szerokość interfejsu przy niższym oknie.

## Ważne

Kontrolki wyboru instrumentu dostępne w mikserze kanałów pozostają, ponieważ służą do przypisywania instrumentów do ścieżek. Usunięte zostały wyłącznie powielone kontrolki dawnego panelu trzech warstw.

Kompilacja nie została potwierdzona w tym środowisku: CMake nie mógł pobrać JUCE z GitHuba z powodu braku połączenia DNS. Po wgraniu zmian do repozytorium należy uruchomić GitHub Actions i sprawdzić wynik budowania VST3.

## 2026-12-19 — 4 dodatkowe ślady aranżera
- Rozszerzono mikser aranżera z 8 do 12 niezależnych śladów.
- Dodano AUX 1–AUX 4 jako cztery dodatkowe ślady z osobną regulacją głośności, panoramy, mute/solo, transpozycji i wyborem instrumentu VST.
- Rozszerzono wewnętrzną pulę śladów, obsługę MIDI, poziomów wyjściowych, ładowania instrumentów i zapisu/odczytu stanu.
- Puste kanały są widoczne jako wolne ślady, aby można było przypisać do nich instrument i ustawić mikser.
- Kanały MIDI 13–16 zachowują dotychczasowe przypisanie do pierwszych czterech śladów aranżera; kanały 9–12 otrzymują nowe, niezależne ślady AUX 1–4.

## Poprawka kompilacji – DrawableButton
- Uzupełniono inicjalizację wszystkich 23 elementów `pluginOpenButtons` w `PluginEditor.cpp`.
- Przyczyną błędu MSVC C2512 było pozostawienie czterech elementów `std::array<juce::DrawableButton, 23>` bez konstruktora domyślnego.
- Dodano jawne konstruktory dla przycisków `open19`–`open22`; zachowano istniejące przyciski i logikę obsługi.
