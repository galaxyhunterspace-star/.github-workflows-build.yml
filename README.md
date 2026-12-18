# Universal Arranger VST3 + VST2 (v0.3.1)

Paczka zaktualizowanych plików projektu (JUCE 8.0.4 + CMake):
- `CMakeLists.txt` — warunkowe wykrywanie `SDKs/VST2_SDK` / `VST2_SDK_PATH`
- `Source/PluginProcessor.h` — pełna deklaracja `TyrosArrangerProcessor` (z `vst2ScanFolders`, `pluginFormatManager` itd.)
- `Source/PluginProcessor.cpp` — zaktualizowane skanowanie VST3 + VST2 (`.dll`) w `scanDefaultVst3Plugins()`
- `Source/PluginEditor.h` i `Source/PluginEditor.cpp` — ikony otwierania wtyczki pod każdym torem, mniejszy minimalny rozmiar `Intro 1 – End 2`, licznik `0–127` przy przesuwaniu suwaka oraz skala `0–127` przy suwakach

Uwaga: pliki `ChordDetector.h`, `StyleParser.h` oraz `StyParser.h` nie były modyfikowane w tym kroku — jeśli budujesz z czystego katalogu, skopiuj je ze swojej poprzedniej paczki `v0.2.1` / `v0.3`.
