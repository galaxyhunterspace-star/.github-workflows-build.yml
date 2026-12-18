#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_core/juce_core.h>
#include <array>
#include <vector>

enum class StyleVendor {
    Auto = 0,
    Yamaha,
    Korg,
    Roland,
    Ketron,
    SMF
};

enum class SectionType {
    Intro1 = 0,
    Intro2,
    MainA,
    MainB,
    MainC,
    MainD,
    FillA,
    FillB,
    FillC,
    FillD,
    Outro1,
    Outro2
};

struct StyleEvent {
    double beatOffset = 0.0;
    double durationBeats = 0.25;
    int trackIndex = 0;
    int midiChannel = 1;
    int noteNumber = 60;
    int velocity = 90;
};

struct StyleSectionData {
    int lengthBars = 4;
    std::vector<StyleEvent> events;
};

class StyleParser {
public:
    juce::String lastDiagnostic;
    StyleVendor detectedVendor = StyleVendor::SMF;
    double tempoBPM = 120.0;
    int timeSigNum = 4;
    int timeSigDen = 4;
    std::array<StyleSectionData, 12> sections;

    bool loadFromFile(const juce::File& file, StyleVendor preferred = StyleVendor::Auto) {
        if (!file.existsAsFile()) {
            lastDiagnostic = "Plik nie istnieje.";
            return false;
        }

        juce::MemoryBlock raw;
        if (!file.loadFileAsData(raw) || raw.getSize() < 16) {
            lastDiagnostic = "Plik jest pusty lub zbyt krotki.";
            return false;
        }

        for (auto& s : sections)
            s.events.clear();

        const auto ext = file.getFileExtension().toLowerCase();
        if (ext == ".pat") {
            detectedVendor = StyleVendor::Ketron;
            return parseKetronPat(raw, preferred);
        }

        detectedVendor = (preferred != StyleVendor::Auto) ? preferred : detectVendor(ext, raw);

        juce::MemoryInputStream stream(raw.getData(), raw.getSize(), false);
        juce::MidiFile midiFile;
        bool parsedSmf = midiFile.readFrom(stream);

        if (!parsedSmf) {
            const auto* bytes = static_cast<const uint8_t*>(raw.getData());
            const size_t size = raw.getSize();
            for (size_t i = 0; i + 14 < size; ++i) {
                if (bytes[i] == 'M' && bytes[i + 1] == 'T' && bytes[i + 2] == 'h' && bytes[i + 3] == 'd') {
                    juce::MemoryInputStream sub(bytes + i, size - i, false);
                    juce::MidiFile embedded;
                    if (embedded.readFrom(sub)) {
                        midiFile = embedded;
                        parsedSmf = true;
                        break;
                    }
                }
            }
        }

        if (!parsedSmf) {
            if (ext == ".sty" || ext == ".prs") {
                detectedVendor = StyleVendor::Yamaha;
                if (parseKetronPat(raw, preferred)) {
                    lastDiagnostic = "Wczytano styl Yamaha (.sty) w trybie awaryjnym (surowe NoteOn).";
                    return true;
                }
            }
            const auto* bytes = static_cast<const uint8_t*>(raw.getData());
            juce::String sig;
            for (size_t i = 0; i < juce::jmin<size_t>(4, raw.getSize()); ++i) {
                const uint8_t b = bytes[i];
                sig += (b >= 32 && b < 127) ? juce::String::charToString(static_cast<juce::juce_wchar>(b)) : ".";
            }
            lastDiagnostic = "Niepoprawny naglowek MIDI/SMF (naglowek: '" + sig + "').";
            return false;
        }

        return populateFromMidiFile(midiFile);
    }

private:
    static StyleVendor detectVendor(const juce::String& ext, const juce::MemoryBlock& raw) {
        if (ext == ".pat") return StyleVendor::Ketron;
        if (ext == ".sty" || ext == ".prs") return StyleVendor::Yamaha;
        if (ext == ".korg" || ext == ".pcg") return StyleVendor::Korg;
        if (ext == ".stl") return StyleVendor::Roland;
        const juce::String header(static_cast<const char*>(raw.getData()), juce::jmin<size_t>(raw.getSize(), 64));
        if (header.containsIgnoreCase("KORG")) return StyleVendor::Korg;
        if (header.containsIgnoreCase("ROLAND")) return StyleVendor::Roland;
        if (header.containsIgnoreCase("KETRON")) return StyleVendor::Ketron;
        return StyleVendor::SMF;
    }

    bool parseKetronPat(const juce::MemoryBlock& raw, StyleVendor) {
        const auto* bytes = static_cast<const uint8_t*>(raw.getData());
        const size_t size = raw.getSize();

        // Check for embedded SMF MThd chunk inside Ketron .pat container
        for (size_t i = 0; i + 14 < size; ++i) {
            if (bytes[i] == 'M' && bytes[i + 1] == 'T' && bytes[i + 2] == 'h' && bytes[i + 3] == 'd') {
                juce::MemoryInputStream sub(bytes + i, size - i, false);
                juce::MidiFile midiFile;
                if (midiFile.readFrom(sub) && populateFromMidiFile(midiFile)) {
                    lastDiagnostic = "Wczytano styl Ketron (.pat) z osadzonym SMF.";
                    return true;
                }
            }
        }

        // Fallback for native binary Ketron .pat blocks: extract MIDI-like note triplets/pairs safely
        int added = 0;
        for (size_t i = 0; i + 3 < size && added < 256; i += 4) {
            const uint8_t status = bytes[i];
            if ((status & 0xF0) == 0x90) {
                const int ch = (status & 0x0F) + 1;
                const int note = static_cast<int>(bytes[i + 1] & 0x7F);
                const int vel = static_cast<int>(bytes[i + 2] & 0x7F);
                if (vel > 0 && note >= 24 && note <= 108) {
                    StyleEvent ev;
                    ev.beatOffset = static_cast<double>((added % 16)) * 0.25;
                    ev.durationBeats = 0.25;
                    ev.midiChannel = ch;
                    ev.trackIndex = juce::jlimit(0, 15, ch - 1);
                    ev.noteNumber = note;
                    ev.velocity = vel;
                    sections[static_cast<size_t>(SectionType::MainA)].events.push_back(ev);
                    ++added;
                }
            }
        }

        if (added > 0) {
            lastDiagnostic = "Wczytano binarny styl Ketron (.pat) - zdarzen: " + juce::String(added);
            return true;
        }

        lastDiagnostic = "Nie rozpoznano struktury pliku Ketron (.pat).";
        return false;
    }

    bool populateFromMidiFile(juce::MidiFile& midiFile) {
        const short timeFormat = midiFile.getTimeFormat();
        if (timeFormat <= 0) {
            lastDiagnostic = "Nieobslugiwany format czasu MIDI.";
            return false;
        }

        midiFile.convertTimestampTicksToSeconds();
        tempoBPM = 120.0;
        for (int t = 0; t < midiFile.getNumTracks(); ++t) {
            const auto* seq = midiFile.getTrack(t);
            if (seq == nullptr) continue;
            for (int i = 0; i < seq->getNumEvents(); ++i) {
                const auto& msg = seq->getEventPointer(i)->message;
                if (msg.isTempoMetaEvent()) {
                    const double spq = msg.getTempoSecondsPerQuarterNote();
                    if (spq > 0.0) tempoBPM = juce::jlimit(40.0, 260.0, 60.0 / spq);
                } else if (msg.isTimeSignatureMetaEvent()) {
                    msg.getTimeSignatureInfo(timeSigNum, timeSigDen);
                }
            }
        }

        const int beatsPerBar = juce::jmax(1, timeSigNum);
        double maxBeatSeen = 0.0;
        int totalEvents = 0;
        for (int t = 0; t < midiFile.getNumTracks(); ++t) {
            const auto* seq = midiFile.getTrack(t);
            if (seq == nullptr) continue;
            for (int i = 0; i < seq->getNumEvents(); ++i) {
                const auto* holder = seq->getEventPointer(i);
                const auto& msg = holder->message;
                if (!msg.isNoteOn()) continue;

                const double beat = msg.getTimeStamp() * (tempoBPM / 60.0);
                maxBeatSeen = juce::jmax(maxBeatSeen, beat);
                const int bar = static_cast<int>(beat / beatsPerBar);
                const size_t secIdx = static_cast<size_t>((bar / 4) % 4) + static_cast<size_t>(SectionType::MainA);

                StyleEvent ev;
                ev.beatOffset = beat;
                ev.durationBeats = 0.25;
                ev.midiChannel = juce::jlimit(1, 16, msg.getChannel());
                ev.trackIndex = juce::jlimit(0, 15, ev.midiChannel - 1);
                ev.noteNumber = msg.getNoteNumber();
                ev.velocity = juce::jlimit<int>(1, 127, static_cast<int>(msg.getVelocity()));
                sections[secIdx].events.push_back(ev);
                ++totalEvents;
            }
        }

        if (totalEvents == 0) {
            lastDiagnostic = "Brak nut MIDI w pliku stylu.";
            return false;
        }

        const int totalBars = juce::jmax(1, static_cast<int>(std::ceil((maxBeatSeen + 0.001) / beatsPerBar)));
        std::vector<StyleEvent> allEventsCopy;
        allEventsCopy.reserve(static_cast<size_t>(totalEvents));

        for (auto& sec : sections) {
            if (sec.events.empty()) continue;
            double secMaxBeat = 0.0;
            for (const auto& ev : sec.events)
                secMaxBeat = juce::jmax(secMaxBeat, ev.beatOffset);
            const int secBars = juce::jmax(1, static_cast<int>(std::ceil((secMaxBeat + 0.001) / beatsPerBar)));
            // Align section loop to 4-bar / 8-bar style phrases when file is long enough
            int alignedBars = secBars;
            if (secBars > 4 && secBars <= 8) alignedBars = 8;
            else if (secBars > 8 && secBars <= 16) alignedBars = 16;
            sec.lengthBars = juce::jlimit(1, 64, alignedBars);
            const double secBeats = static_cast<double>(sec.lengthBars * beatsPerBar);
            for (auto& ev : sec.events) {
                ev.beatOffset = std::fmod(ev.beatOffset, secBeats);
                if (ev.beatOffset < 0.0) ev.beatOffset += secBeats;
                allEventsCopy.push_back(ev);
            }
        }

        auto& mainA = sections[static_cast<size_t>(SectionType::MainA)];
        if (mainA.events.empty() && !allEventsCopy.empty()) {
            const double mainBeats = static_cast<double>(4 * beatsPerBar);
            mainA.lengthBars = 4;
            for (auto ev : allEventsCopy) {
                ev.beatOffset = std::fmod(ev.beatOffset, mainBeats);
                mainA.events.push_back(ev);
            }
        }

        // Also ensure MainB/MainC/MainD have fallback events if empty so switching never goes silent
        for (size_t idx = static_cast<size_t>(SectionType::MainB);
             idx <= static_cast<size_t>(SectionType::MainD); ++idx) {
            if (sections[idx].events.empty() && !mainA.events.empty()) {
                sections[idx] = mainA;
            }
        }

        lastDiagnostic = "Wczytano zdarzen: " + juce::String(totalEvents) + " (taktow: " + juce::String(totalBars) + ")";
        return true;
    }
};
