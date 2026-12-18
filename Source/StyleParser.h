#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_core/juce_core.h>
#include <array>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdint>

enum class StyleVendor { Auto = 0, Yamaha, Korg, Roland, Ketron, SMF };

enum class SectionType {
    Intro1 = 0, Intro2, Intro3,
    MainA, MainB, MainC, MainD,
    FillA, FillB, FillC, FillD,
    Outro1, Outro2, Outro3,
    Break
};

static constexpr int kStyleSectionCount = 15;

struct StyleEvent {
    double beatOffset = 0.0;
    double durationBeats = 0.25;
    int trackIndex = 0;
    int midiChannel = 1;
    int noteNumber = 60;
    int velocity = 90;
};

struct StyleSectionData {
    int lengthBars = 1;
    std::vector<StyleEvent> events;
};

class StyleParser {
public:
    juce::String lastDiagnostic;
    StyleVendor detectedVendor = StyleVendor::SMF;
    double tempoBPM = 120.0;
    int timeSigNum = 4;
    int timeSigDen = 4;
    std::array<StyleSectionData, kStyleSectionCount> sections;

    bool hasSection(SectionType section) const {
        const auto index = static_cast<size_t>(section);
        return index < sections.size() && !sections[index].events.empty();
    }

    bool loadFromFile(const juce::File& file, StyleVendor preferred = StyleVendor::Auto) {
        if (!file.existsAsFile()) { lastDiagnostic = "File does not exist."; return false; }
        juce::MemoryBlock raw;
        if (!file.loadFileAsData(raw) || raw.getSize() < 16) { lastDiagnostic = "File is empty or too short."; return false; }
        clear();

        const auto ext = file.getFileExtension().toLowerCase();
        detectedVendor = (preferred != StyleVendor::Auto) ? preferred : detectVendor(ext, raw);
        juce::MidiFile midiFile;
        bool parsedSmf = readEmbeddedMidi(raw, midiFile);

        if (!parsedSmf) {
            const auto* bytes = static_cast<const uint8_t*>(raw.getData());
            juce::String sig;
            for (size_t i = 0; i < juce::jmin<size_t>(8, raw.getSize()); ++i) {
                const auto b = bytes[i];
                sig += (b >= 32 && b < 127) ? juce::String::charToString(static_cast<juce::juce_wchar>(b)) : ".";
            }
            lastDiagnostic = "Could not locate a valid embedded Standard MIDI sequence. Header: '" + sig +
                "'. This file may use an unsupported native style container.";
            return false;
        }
        return populateFromMidiFile(midiFile, ext);
    }

private:
    struct SectionMarker { double tick = 0.0; SectionType section = SectionType::MainA; };

    void clear() {
        for (auto& s : sections) { s.events.clear(); s.lengthBars = 1; }
        tempoBPM = 120.0; timeSigNum = 4; timeSigDen = 4;
        lastDiagnostic.clear();
    }

    static StyleVendor detectVendor(const juce::String& ext, const juce::MemoryBlock& raw) {
        if (ext == ".pat") return StyleVendor::Ketron;
        if (ext == ".sty" || ext == ".prs" || ext == ".bcs" || ext == ".sst") return StyleVendor::Yamaha;
        if (ext == ".korg" || ext == ".pcg") return StyleVendor::Korg;
        if (ext == ".stl") return StyleVendor::Roland;
        const juce::String header(static_cast<const char*>(raw.getData()), juce::jmin<size_t>(raw.getSize(), 64));
        if (header.containsIgnoreCase("KORG")) return StyleVendor::Korg;
        if (header.containsIgnoreCase("ROLAND")) return StyleVendor::Roland;
        if (header.containsIgnoreCase("KETRON")) return StyleVendor::Ketron;
        return StyleVendor::SMF;
    }

    static bool readEmbeddedMidi(const juce::MemoryBlock& raw, juce::MidiFile& result) {
        juce::MemoryInputStream direct(raw.getData(), raw.getSize(), false);
        if (result.readFrom(direct)) return true;
        const auto* bytes = static_cast<const uint8_t*>(raw.getData());
        const size_t size = raw.getSize();
        for (size_t i = 0; i + 14 < size; ++i) {
            if (bytes[i] == 'M' && bytes[i + 1] == 'T' && bytes[i + 2] == 'h' && bytes[i + 3] == 'd') {
                juce::MemoryInputStream embedded(bytes + i, size - i, false);
                juce::MidiFile candidate;
                if (candidate.readFrom(embedded)) { result = candidate; return true; }
            }
        }
        return false;
    }

    static juce::String compactLabel(juce::String label) {
        label = label.trim().toUpperCase();
        label = label.removeCharacters(" _-.:/\\\t\r\n");
        return label;
    }

    static bool sectionFromLabel(const juce::String& rawLabel, SectionType& out) {
        const auto s = compactLabel(rawLabel);
        if (s == "SFF1" || s == "SFF2" || s == "SINT" || s == "ENDSEC" || s.isEmpty()) return false;
        if (s == "INTROA" || s == "INTRO1" || s == "INTROI") { out = SectionType::Intro1; return true; }
        if (s == "INTROB" || s == "INTRO2" || s == "INTROII") { out = SectionType::Intro2; return true; }
        if (s == "INTRO C" || s == "INTROC" || s == "INTRO3" || s == "INTROIII") { out = SectionType::Intro3; return true; }
        if (s == "MAINA" || s == "VAR1" || s == "VARIATIONA") { out = SectionType::MainA; return true; }
        if (s == "MAINB" || s == "VAR2" || s == "VARIATIONB") { out = SectionType::MainB; return true; }
        if (s == "MAINC" || s == "VAR3" || s == "VARIATIONC") { out = SectionType::MainC; return true; }
        if (s == "MAIND" || s == "VAR4" || s == "VARIATIOND") { out = SectionType::MainD; return true; }
        if (s == "BREAK" || s == "FILLINBA" || s == "FILLBA") { out = SectionType::Break; return true; }
        if (s == "FILLINAA" || s == "FILLAA" || s == "FILLA" || s == "FILL1") { out = SectionType::FillA; return true; }
        if (s == "FILLINBB" || s == "FILLBB" || s == "FILLB" || s == "FILL2") { out = SectionType::FillB; return true; }
        if (s == "FILLINCC" || s == "FILLCC" || s == "FILLC" || s == "FILL3") { out = SectionType::FillC; return true; }
        if (s == "FILLINDD" || s == "FILLDD" || s == "FILLD" || s == "FILL4") { out = SectionType::FillD; return true; }
        if (s == "ENDINGA" || s == "OUTROA" || s == "ENDING1" || s == "END1") { out = SectionType::Outro1; return true; }
        if (s == "ENDINGB" || s == "OUTROB" || s == "ENDING2" || s == "END2") { out = SectionType::Outro2; return true; }
        if (s == "ENDINGC" || s == "OUTROC" || s == "ENDING3" || s == "END3") { out = SectionType::Outro3; return true; }
        return false;
    }

    bool populateFromMidiFile(juce::MidiFile& midiFile, const juce::String& ext) {
        const short ppq = midiFile.getTimeFormat();
        if (ppq <= 0) { lastDiagnostic = "Unsupported MIDI time format (SMPTE instead of PPQ)."; return false; }

        std::vector<SectionMarker> markers;
        std::vector<int> trackSections(static_cast<size_t>(midiFile.getNumTracks()), -1);
        int noteCount = 0;

        // Read global tempo, meter, track names and Yamaha SFF section markers.
        for (int t = 0; t < midiFile.getNumTracks(); ++t) {
            const auto* seq = midiFile.getTrack(t);
            if (seq == nullptr) continue;
            for (int i = 0; i < seq->getNumEvents(); ++i) {
                const auto& msg = seq->getEventPointer(i)->message;
                if (msg.isTempoMetaEvent()) {
                    const double spq = msg.getTempoSecondsPerQuarterNote();
                    if (spq > 0.0) tempoBPM = juce::jlimit(20.0, 400.0, 60.0 / spq);
                } else if (msg.isTimeSignatureMetaEvent()) {
                    msg.getTimeSignatureInfo(timeSigNum, timeSigDen);
                } else if (msg.isTrackNameEvent()) {
                    SectionType section;
                    if (sectionFromLabel(msg.getTextFromTextMetaEvent(), section))
                        trackSections[static_cast<size_t>(t)] = static_cast<int>(section);
                } else if (msg.isTextMetaEvent() && msg.getMetaEventType() == 0x06) {
                    SectionType section;
                    if (sectionFromLabel(msg.getTextFromTextMetaEvent(), section))
                        markers.push_back({ msg.getTimeStamp(), section });
                }
            }
        }

        std::stable_sort(markers.begin(), markers.end(), [](const auto& a, const auto& b) { return a.tick < b.tick; });
        const bool hasMarkers = !markers.empty();
        bool hasTrackSectionNames = false;
        for (const int s : trackSections) if (s >= 0) { hasTrackSectionNames = true; break; }
        const bool isYamahaStyle = (detectedVendor == StyleVendor::Yamaha || ext == ".sty" || ext == ".prs" || ext == ".bcs" || ext == ".sst");

        if (!hasMarkers && !hasTrackSectionNames && isYamahaStyle) {
            lastDiagnostic = "Yamaha style MIDI data was found, but no recognized section markers were found (Main A, Fill In AA, Intro A, Ending A, etc.). Refusing to label the whole style as Main A.";
            return false;
        }

        const double beatsPerBar = juce::jmax(1.0, static_cast<double>(timeSigNum) * 4.0 / juce::jmax(1, timeSigDen));
        for (int t = 0; t < midiFile.getNumTracks(); ++t) {
            int activeMarker = -1;
            const auto* seq = midiFile.getTrack(t);
            if (seq == nullptr) continue;
            for (int i = 0; i < seq->getNumEvents(); ++i) {
                const auto& msg = seq->getEventPointer(i)->message;
                if (!msg.isNoteOn()) continue;
                const double tick = msg.getTimeStamp();
                int sectionIndex = -1;
                double sectionStartTick = 0.0;
                double sectionEndTick = -1.0;

                if (hasMarkers) {
                    while (activeMarker + 1 < static_cast<int>(markers.size()) && markers[static_cast<size_t>(activeMarker + 1)].tick <= tick)
                        ++activeMarker;
                    if (activeMarker >= 0) {
                        sectionIndex = static_cast<int>(markers[static_cast<size_t>(activeMarker)].section);
                        sectionStartTick = markers[static_cast<size_t>(activeMarker)].tick;
                        if (activeMarker + 1 < static_cast<int>(markers.size()))
                            sectionEndTick = markers[static_cast<size_t>(activeMarker + 1)].tick;
                    }
                } else if (trackSections[static_cast<size_t>(t)] >= 0) {
                    sectionIndex = trackSections[static_cast<size_t>(t)];
                } else if (!hasTrackSectionNames) {
                    // Generic .mid/.kar files have no arranger semantics: keep a truthful single Main A fallback.
                    sectionIndex = static_cast<int>(SectionType::MainA);
                }

                if (sectionIndex < 0 || sectionIndex >= kStyleSectionCount) continue;
                auto& section = sections[static_cast<size_t>(sectionIndex)];
                StyleEvent ev;
                ev.beatOffset = juce::jmax(0.0, (tick - sectionStartTick) / static_cast<double>(ppq));
                ev.durationBeats = 0.25;
                ev.midiChannel = juce::jlimit(1, 16, msg.getChannel());
                ev.trackIndex = juce::jlimit(0, 15, ev.midiChannel - 1);
                ev.noteNumber = msg.getNoteNumber();
                ev.velocity = juce::jlimit(1, 127, static_cast<int>(msg.getVelocity()));
                section.events.push_back(ev);
                ++noteCount;

                if (sectionEndTick > sectionStartTick) {
                    const int bars = juce::jlimit(1, 255, static_cast<int>(std::ceil(((sectionEndTick - sectionStartTick) / ppq) / beatsPerBar - 1.0e-9)));
                    section.lengthBars = juce::jmax(section.lengthBars, bars);
                }
            }
        }

        if (noteCount == 0) {
            lastDiagnostic = "No playable NoteOn events were found inside recognized style sections.";
            return false;
        }

        int detectedSections = 0;
        juce::StringArray names;
        for (int i = 0; i < kStyleSectionCount; ++i) {
            auto& sec = sections[static_cast<size_t>(i)];
            if (sec.events.empty()) continue;
            ++detectedSections;
            const auto maxBeat = std::max_element(sec.events.begin(), sec.events.end(),
                [](const StyleEvent& a, const StyleEvent& b) { return a.beatOffset < b.beatOffset; })->beatOffset;
            const int noteBars = juce::jlimit(1, 255, static_cast<int>(std::ceil((maxBeat + 0.001) / beatsPerBar)));
            sec.lengthBars = juce::jmax(sec.lengthBars, noteBars);
            names.add(sectionDisplayName(static_cast<SectionType>(i)));
        }

        lastDiagnostic = "Loaded " + juce::String(noteCount) + " notes in " + juce::String(detectedSections) +
            " sections: " + names.joinIntoString(", ") + (hasMarkers ? " (MIDI marker events)" : " (track-name sections)");
        return detectedSections > 0;
    }

    static juce::String sectionDisplayName(SectionType s) {
        switch (s) {
            case SectionType::Intro1: return "Intro A"; case SectionType::Intro2: return "Intro B"; case SectionType::Intro3: return "Intro C";
            case SectionType::MainA: return "Main A"; case SectionType::MainB: return "Main B"; case SectionType::MainC: return "Main C"; case SectionType::MainD: return "Main D";
            case SectionType::FillA: return "Fill In AA"; case SectionType::FillB: return "Fill In BB"; case SectionType::FillC: return "Fill In CC"; case SectionType::FillD: return "Fill In DD";
            case SectionType::Outro1: return "Ending A"; case SectionType::Outro2: return "Ending B"; case SectionType::Outro3: return "Ending C";
            case SectionType::Break: return "Break";
        }
        return "Unknown";
    }
};
