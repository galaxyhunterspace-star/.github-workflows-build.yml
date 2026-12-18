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
