# Universal Arranger VST3 + VST2 (v0.3)

Wieloformatowy aranżer VST3/VST2 oparty o **JUCE 8.0.4** i **CMake**.

## Zmiany w v0.3
- **Obsługa VST2 (`.dll`):** warunkowe podpięcie `SDKs/VST2_SDK` w `CMakeLists.txt` (`UNIVERSAL_ARRANGER_HAS_VST2`), rejestracja `juce::VSTPluginFormat` w `PluginProcessor.cpp` oraz odblokowanie ścieżek VST2 w `VstPathsOptionsWindow`.
- **Ikona otwierania wtyczki pod każdym torem:** dedykowany przycisk `DrawableButton` bezpośrednio pod selektorem instrumentu każdego z 16 kanałów.
- **Mniejszy minimalny rozmiar panelu Intro 1 – End 2:** `panelBounds[4]` można teraz zmniejszyć do `320 × 48` (w skali bazowej 1600×700).
- **Cyfrowy podgląd głośności 0–127:** podczas przesuwania suwaka głośności pojawia się licznik `0..127`.
- **Skala 0–127 przy suwakach:** podziałka i wartości `0, 32, 64, 96, 127` przy każdym suwaku kanału.
