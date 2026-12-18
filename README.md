# Universal Arranger (VST3 + Standalone)

Projekt JUCE 8 (CMake) dla wtyczki arrangera z hostingiem instrumentów VST3 (oraz opcjonalnie VST2 po dodaniu nagłówków SDK do `SDKs/VST2_SDK`).

## Zawartość
- `CMakeLists.txt` — konfiguracja CMake (pobiera JUCE 8.0.4 przez `FetchContent`).
- `Source/` — kod źródłowy (`PluginProcessor`, `PluginEditor`, `StyleParser`, `StyParser`, `ChordDetector`).
- `.github/workflows/build.yml` — automatyczny build na GitHub Actions (`windows-2022`, Release x64).

## Zmiany w v0.4.7
- Poprawiony import stylów `.sty` / `.prs` (`StyleParser.h`): wyszukiwanie osadzonego nagłówka `MThd`, awaryjny fallback na surowe `NoteOn` oraz diagnostyka nagłówka pliku.
- Podgląd aktualnie skanowanego modułu (`currentScanningPlugin` / `scanStatusLabel`) oraz odporność SEH na błędy podczas skanowania wtyczek.

## Zmiany w v0.4.8
- Naprawiono błąd MSVC `C2712` (`Cannot use __try in functions that require object unwinding`) w `safeFindVst2TypesSEH` poprzez wydzielenie wywołania poza ramę z `ScopedLock`.

## Zmiany w v0.4.9
- Ciągła pętla stylu z obsługą zawijania na granicy pętli (`wraps` / `wrapEnd`) oraz dynamiczną długością sekcji w `StyleParser.h`.
- Skanowanie VST3 nie traktuje braku `moduleinfo.json` jako błędu krytycznego.
- Diagnostyka kodów SEH dla VST2 podczas skanowania.

## Zmiany w v0.4.10
- Ciągła pętla stylu: wyrównanie długości sekcji do fraz (4/8/16 taktów), fallback dla `MainA`–`MainD` oraz kontrola granicy taktu wg `beatsPerBar`.
- Zaostrzona filtracja efektów przed skanowaniem dla **VST3 i VST2** (pomijanie znanych FX po nazwie/ścieżce oraz metadanych `moduleinfo.json`), aby ograniczyć ryzyko wywalania DAW.

## Zmiany w v0.4.11
- Po zapisaniu konfiguracji folderów (`scan_folders.xml`) skanowanie VST3 nie dopisuje już domyślnych ścieżek ani `Common Files\VST3`, gdy lista VST3 jest pusta.
- Rozszerzona filtracja efektów (w tym `filterKnownPluginsToInstrumentsOnly()`), aby efekty nie trafiały do listy instrumentów.

## Zmiany w v0.4.12
- Poprawione odgrywanie i zapętlanie stylów (`StyleParser.h`, `PluginProcessor.cpp`): zachowanie dokładnej liczby taktów (1-taktowy styl powtarza się takt po takcie, wielotaktowy zapętla się w całości).
- Pełny fallback stylu dla sekcji, aby przełączanie sekcji nie powodowało ciszy.
- Obsługa wszystkich trybów startu (`START: BUTTON`, `HOLD TO PLAY`, `PLAY UNTIL STOP`) oraz czysty `NoteOff` przed ponownym wyzwoleniem nuty przy powtórzeniu.

## Zmiany w v0.4.13
- Naprawiono brak dźwięku z hostowanych pluginów VST3/VST2 podczas odgrywania stylu (`PluginProcessor.cpp`):
  - Wywoływane jest `enableAllBuses()` oraz `setPlayConfigDetails(0, 2, ...)` przy ładowaniu pluginu i w `prepareToPlay`.
  - Dopasowywany jest rozmiar bufora `trackBuf` do `getTotalNumOutputChannels()` pluginu.
  - Dodano duplikowanie komunikatów MIDI na kanał 1 (obok oryginalnego kanału stylu) dla wtyczek ignorujących kanał wejściowy MIDI.

## Zmiany w v0.4.14
- Automatyczne otwieranie okna instrumentu VST po załadowaniu na track.
- Przycisk **PIN / PINNED** na pasku okna wtyczki (`HostedPluginEditorWindow`), włączający `setAlwaysOnTop(true)`, aby okno nie znikało po kliknięciu w inne miejsce.

## Zmiany w v0.4.15
- Rozbudowano `ChordDetector.h` o rozpoznawanie akordów: dur, moll, 7, maj7, m7, m7b5, dim, aug, sus2, sus4 oraz przewrotów (`/bas`).
- Naprawiono aktualizację `currentChord` w czasie gry (w tym reset po puszczeniu wszystkich klawiszy oraz obsługę `FullKeyboard`).
- Dodano transpozycję ścieżek akompaniamentu (poza perkusją na ch. 10) według wykrytego akordu.

## Zmiany w v0.4.16
- Rozpoznawanie akordów (`heldLeftHandNotes`) odbywa się wyłącznie na lewej ręce, czyli dla nut poniżej `splitPoint` (usunięto wyjątek `FullKeyboard` czytający prawą rękę).

## Zmiany w v0.4.17
- Dodano 3 partie solowe (łącznie 19 kanałów miksera): **MAIN** (17), **INST 2** (18), **INST 3** (19).
- Podział klawiatury na strefy: lewa ręka (akordy `< splitPoint`) oraz 3 strefy solo (`soloSplitPoint1`, `soloSplitPoint2`) umożliwiające jednoczesną grę na trzech instrumentach z akompaniamentem.

## Zmiany w v0.4.19
- Pasek zakresów nad klawiaturą (`SplitPointMarker`): kolorowe strefy **LEFT**, **MAIN**, **INST 2**, **INST 3** z nazwami nut (np. `C4`, `G4`, `C6`) oraz przeciąganymi uchwytami do regulacji szerokości każdego zakresu.

## Zmiany w v0.4.20
- Nowy interfejs **GALAXY HUNTER** inspirowany załączonym zdjęciem: szczotkowane aluminium, niebieskie podświetlenie LED, podwójny ekran (Style/Part/Variation + mikser suwakowy z miernikami LED), sekcje kontrolerów (GLOBAL/MEDIA/SETTINGS/EXIT, MODE, PLAYER 1/2, PAD/SYNTH, CUTOFF/RESONANCE/FX, ARPEGGIO/SPLIT/LOWER/UPPER/DUAL/HOLD).
- Transport i sekcje stylu bezpośrednio nad klawiaturą (INTRO 1–3, VARIATION 1–4, BREAK, ENDING 1–2, transport, START/STOP, SYNC START, FADE, RESET, TAP TEMPO, TEMPO -/+) oraz zachowany pasek zakresów `SplitPointMarker`.

## Zmiany w v0.4.21
- Lewa ręka (`< splitPoint`) odgrywa wyłącznie akordy/aranżacje stylu i nie jest kierowana do śladów solowych.
- Trzy strefy solowe mają wyraźne przypisanie do śladów **T1–T8** (`soloZoneTrack[0..2]`), wraz z nazwą załadowanego instrumentu.
- Interfejs automatycznie dopasowuje wysokość wirtualną po aktywacji klawiatury, dzięki czemu suwaki i przyciski T1–T8 pozostają w pełni widoczne.

## Zmiany w v0.4.22
- Poprawiono literały łańcuchowe w `tileLabels` (`Source/PluginEditor.cpp`), zastępując surowe znaki nowej linii sekwencjami `\n` (naprawa błędu MSVC `C2001`).

## Zmiany w v0.4.23
- Zamieniono nieistniejące `juce::ColourGradient::addColorStop` na `clearColours()` + `addColour()` w `Source/PluginEditor.cpp` (naprawa błędu MSVC `C2039`).
- Dodano deklarację `mouseDown(const juce::MouseEvent& e) override` w `TyrosArrangerEditor` (`Source/PluginEditor.h`, naprawa błędu MSVC `C2509`).

## Zmiany w v0.4.24
- Dodano jawne rzutowanie `static_cast<int>(SectionType::MainA)` przed dodawaniem `selectedVariationSlot % 4` w `Source/PluginEditor.cpp` (naprawa błędu MSVC `C2676`).

## Zmiany w v0.4.25
- Usunięto nieużywane pokrętła (`macroKnobs`, `synthKnobs`, `fxKnobs`) i zwolniono miejsce na ekranie.
- Podzielono mikser przy wyświetlaczu na dwa banki z przełącznikiem: **SOLO (T1–T8)** oraz **STYLE (RHY1–PHR2)**.
- Dodano niezależne włączniki warstw solowych **L1 ON / L2 ON / L3 ON** oraz szybki wybór VSTi dla każdej warstwy (możliwość gry 1, 2 lub wszystkimi 3 warstwami naraz; lewa ręka pozostaje oddzielnie dla akordów/aranżacji).
- Usunięto sztywne ograniczenie proporcji okna, aby umożliwić skalowanie wszerz i zwiększanie liczby widocznych klawiszy (białych i czarnych).

## Audyt i poprawki (2026-12-18)
- Ujednolicono transformację współrzędnych GUI dla malowania, obsługi kliknięć i rozmieszczania kontrolek. Wcześniej po pokazaniu klawiatury malowanie i hit-testing nadal używały wysokości 700 px, mimo że layout przechodził na 930 px; powodowało to przesunięcia i błędne trafianie w kontrolki.
- Klawiatura ekranowa ma teraz 42 białe klawisze (C2–B7). Zwiększanie szerokości okna poszerza klawisze zamiast dodawać zakres wykraczający poza obsługiwany zakres MIDI i powielać najwyższe nuty.
- Wbudowany instrument awaryjny obsługuje teraz nuty MIDI z trzech stref solowych, tak jak instrumenty hostowane VST; wcześniej strefy były przekazywane wyłącznie do hostowanych wtyczek.
- Wbudowany instrument awaryjny otrzymuje także zdarzenia MIDI aranżera, a zwalnianie nut uwzględnia kanał MIDI, aby nie wyciszać przypadkowo tej samej wysokości z innego kanału.
- Dodano czyste wyzwalanie głosu wewnętrznego przy ponownym ataku nuty aranżera.
- Weryfikacja kompilacji nie mogła zostać zakończona w tym środowisku: CMake nie pobrał JUCE 8.0.4 z GitHub z powodu braku dostępu DNS/sieci. Kod wymaga końcowego builda na maszynie z JUCE pobieranym przez FetchContent.


## Poprawki interfejsu i klawiatury (2026-12-18, kolejna rewizja)
- Zastąpiono kruche, ręcznie rysowane przełączniki VIEW/BANK dwoma rzeczywistymi przyciskami GUI: **ARRANGER MIXER** (kanały akompaniamentu) i **SOLO SOUNDS** (trzy warstwy solowe). Przełączanie ustawia widok bezpośrednio i nie zależy od trafiania w ręcznie wyliczane prostokąty.
- Naprawiono wybór sekcji na ekranie: VAR 1–4 wybiera Main A–D, a Var 5–8 wybiera Fill A–D. Wcześniej kafelki Fill A–D błędnie kierowały do Main A–D.
- Przycisk FILL przechodzi kolejno przez Fill A, B, C i D.
- Klawiatura ekranowa podświetla teraz wyłącznie dokładne nuty aktualnie wciśnięte, a nie wszystkie wystąpienia trzech klas dźwięku akordu (co dawało wrażenie sześciu naciśniętych klawiszy przy akordzie trzydźwiękowym).
- Stan nut jest aktualizowany zarówno dla wejścia MIDI, jak i wirtualnej klawiatury.

## ARR_FIXED_v3 update (2026-12-18)

- The arranger mixer now derives its visible channel count from the loaded style's active MIDI channels (up to the eight arranger lanes supported by the current 19-slot audio engine). Empty style lanes are hidden; an empty style shows a load-style message.
- Style playback is routed to the dedicated arranger mixer bank (processor tracks 8-15), so the mixer controls and meters address the same tracks that receive arranger MIDI. This prevents arranger channels from sharing the solo/live track bank.
- The solo mixer follows the three configured solo-layer track assignments. Changing a layer's track selector immediately refreshes the mixer labels and channel bindings; all eight selectable live tracks are now accepted.
- Added a UI SCALE selector (60%, 70%, 80%, 90%, 100%). The whole interface and child-control positions use the same scale transform, with the layout centered in the available editor area.
- Startup sizing now uses a larger portion of the primary display and supports smaller editor dimensions without forcing the previous 1120 x 560 minimum.

Build status: source-level structural checks completed. A full JUCE build could not be run in this environment because the cached CMake build has no generated top-level Makefile and JUCE source checkout is not present locally; network fetching is unavailable here.

## ARR_FIXED_v6 – Yamaha style section detection
- Replaced the previous `Main A`-only MIDI import with Yamaha SFF marker parsing. Section starts are read from MIDI Marker meta-events (meta type 0x06), including `Intro A-C`, `Main A-D`, `Fill In AA/DD`, `Ending A-C`, and `Break` / `Fill In BA`.
- Note events are assigned to the section active at their absolute MIDI tick position, and their beat offsets are made relative to the section marker. Section loop lengths are estimated from the next recognized marker and the time signature.
- Added the missing Intro C, Ending C, and Break section slots to the internal section model and dynamic screen tiles.
- Track-name based section detection is retained as a fallback. Generic `.mid` / `.kar` files without style markers are still imported as a single Main A, but Yamaha `.sty` / `.prs` / `.bcs` / `.sst` files without recognized markers now fail with a clear diagnostic instead of being falsely reported as a valid one-section style.
- Removed the unsafe raw NoteOn-byte fallback for Yamaha styles. It could interpret arbitrary binary data as notes and invent a false Main A section.
- Corrected timing conversion: section positions now use the MIDI file's PPQ tick resolution directly, rather than multiplying converted seconds by one global tempo.

## Yamaha SFF parser repair (2026-12-18, V7)
- The Yamaha `.sty` container is now read as its declared SMF portion (`MThd` + the declared `MTrk` chunks), while trailing proprietary chunks such as `CASM`, `OTSc`, `FNRc`, `MDB` and `MH` are excluded from the MIDI reader. This avoids relying on a generic MIDI reader's handling of Yamaha extension chunks.
- Section labels are collected from MIDI Marker events and also accepted from Text, Cue Point and Track Name meta-events used by some converters.
- Explicit section markers are retained as section-presence metadata independently of whether that section contains NoteOn events. The screen can therefore show every section actually declared by the style, instead of hiding a marked section because its note list is empty.
- Duplicate markers at the same tick are collapsed to the last boundary; section lengths are also derived from consecutive section markers.
- Expanded the recognized Main/Variation aliases and added diagnostics showing the labels inspected and recognized marker count.
- Reference behavior was checked against the Yamaha SFF documentation and the JZZ Yamaha STY reader, which splits the SMF track at MIDI Marker events and treats each marker label as a separate style part.

Build note: a complete JUCE/MSVC build still needs to be run in the user's GitHub Actions environment. No successful VST3 build is claimed here.

## Integrated arranger + per-track mixer update (2026-12-19)

- Section metadata is retained even when a marked MIDI section contains no NoteOn events. Marker-only Yamaha styles can now load and display their declared sections.
- Section duration is derived from consecutive recognized MIDI section markers; the final section uses the end of the declared MIDI track data. Duplicate marker positions are collapsed before section assignment.
- INTRO sections automatically move to the first available MAIN variation. FILL AA/DD and BREAK (Fill In BA) run as transition sections and return to the selected/available MAIN variation. ENDING A-C stop playback when their section duration completes.
- FILL requests made while stopped are also queued to return to MAIN after the fill has played once.
- MIDI note gate durations are taken from matching NoteOff events where available. NoteOff events that fall into a later audio block are scheduled instead of being silently dropped.
- Per-track mixer transpose is now semitone-based (-24..+24), and each track has independent stereo pan (-100% L to +100% R), volume, MUTE and SOLO.
- Live keyboard layers and arranger tracks both apply their own track transpose. Drum channel 10 remains untransposed by the arranger transpose stage.
- Mixer transpose and pan values are saved/restored with the plugin state. Existing `octave` state values remain accepted as a backward-compatible fallback.
- Existing plugin instances and arranger track routing are retained; changing MAIN does not recreate or reset mixer slots.

Build verification: source-level checks only. A complete JUCE/MSVC build must still be run by GitHub Actions or on a Windows machine with CMake network access to fetch JUCE 8.0.4. No successful compiled build is claimed in this package.
