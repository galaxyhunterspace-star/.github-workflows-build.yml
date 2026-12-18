#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_core/juce_core.h>
#include <array>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>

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
    bool present = false; // true when the source style explicitly contains this section marker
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
    std::array<int, 16> channelPrograms{};
    std::array<juce::String, 16> channelInstrumentNames{};

    bool hasSection(SectionType section) const {
        const auto index = static_cast<size_t>(section);
        return index < sections.size() && (sections[index].present || !sections[index].events.empty());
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
        for (auto& s : sections) { s.events.clear(); s.lengthBars = 1; s.present = false; }
        tempoBPM = 120.0; timeSigNum = 4; timeSigDen = 4;
        channelPrograms.fill(-1);
        for (auto& name : channelInstrumentNames) name.clear();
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

    static uint32_t readBE32(const uint8_t* p) noexcept {
        return (static_cast<uint32_t>(p[0]) << 24)
             | (static_cast<uint32_t>(p[1]) << 16)
             | (static_cast<uint32_t>(p[2]) << 8)
             |  static_cast<uint32_t>(p[3]);
    }

    // Yamaha SFF files are Standard MIDI File data followed by proprietary
    // chunks (CASM, OTSc, FNRc, MDB, MH...). Some MIDI readers reject the
    // trailing Yamaha chunks. Build a clean SMF containing only MThd/MTrk.
    static bool readCleanSmfAt(const uint8_t* bytes, size_t size, size_t start, juce::MidiFile& result) {
        if (start + 14 > size || std::memcmp(bytes + start, "MThd", 4) != 0) return false;
        const uint32_t headerLength = readBE32(bytes + start + 4);
        if (headerLength < 6 || headerLength > 1024 || start + 8u + headerLength > size) return false;
        const uint16_t trackCount = static_cast<uint16_t>((bytes[start + 10] << 8) | bytes[start + 11]);
        if (trackCount == 0 || trackCount > 64) return false;

        juce::MemoryBlock clean;
        clean.append(bytes + start, 8u + headerLength);
        size_t pos = start + 8u + headerLength;
        unsigned int tracksRead = 0;
        while (pos + 8 <= size && tracksRead < trackCount) {
            const uint32_t chunkLength = readBE32(bytes + pos + 4);
            if (chunkLength > size - pos - 8) return false;
            if (std::memcmp(bytes + pos, "MTrk", 4) == 0) {
                clean.append(bytes + pos, 8u + chunkLength);
                ++tracksRead;
            }
            pos += 8u + chunkLength;
        }
        if (tracksRead != trackCount) return false;
        juce::MemoryInputStream stream(clean.getData(), clean.getSize(), false);
        juce::MidiFile candidate;
        if (!candidate.readFrom(stream) || candidate.getNumTracks() == 0 || candidate.getTimeFormat() <= 0)
            return false;
        result = candidate;
        return true;
    }

    static bool readEmbeddedMidi(const juce::MemoryBlock& raw, juce::MidiFile& result) {
        const auto* bytes = static_cast<const uint8_t*>(raw.getData());
        const size_t size = raw.getSize();
        // Prefer a sanitized SMF parse, which deliberately ignores Yamaha's
        // non-MIDI chunks after the declared MIDI track(s).
        for (size_t i = 0; i + 14 <= size; ++i) {
            if (bytes[i] == 'M' && bytes[i + 1] == 'T' && bytes[i + 2] == 'h' && bytes[i + 3] == 'd')
                if (readCleanSmfAt(bytes, size, i, result)) return true;
        }
        // Plain SMF fallback for unusual but valid files.
        juce::MemoryInputStream direct(raw.getData(), raw.getSize(), false);
        return result.readFrom(direct) && result.getNumTracks() > 0 && result.getTimeFormat() > 0;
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
        if (s == "INTROC" || s == "INTRO3" || s == "INTROIII") { out = SectionType::Intro3; return true; }
        if (s == "MAINA" || s == "MAIN1" || s == "VAR1" || s == "VARIATIONA" || s == "VARIATION1") { out = SectionType::MainA; return true; }
        if (s == "MAINB" || s == "MAIN2" || s == "VAR2" || s == "VARIATIONB" || s == "VARIATION2") { out = SectionType::MainB; return true; }
        if (s == "MAINC" || s == "MAIN3" || s == "VAR3" || s == "VARIATIONC" || s == "VARIATION3") { out = SectionType::MainC; return true; }
        if (s == "MAIND" || s == "MAIN4" || s == "VAR4" || s == "VARIATIOND" || s == "VARIATION4") { out = SectionType::MainD; return true; }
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

    static juce::String gmProgramName(int program) {
        static const char* names[128] = {
            "Acoustic Grand Piano", "Bright Piano", "Electric Grand", "Honky-tonk Piano", "Electric Piano 1", "Electric Piano 2", "Harpsichord", "Clavinet",
            "Celesta", "Glockenspiel", "Music Box", "Vibraphone", "Marimba", "Xylophone", "Tubular Bells", "Dulcimer",
            "Drawbar Organ", "Percussive Organ", "Rock Organ", "Church Organ", "Reed Organ", "Accordion", "Harmonica", "Tango Accordion",
            "Nylon Guitar", "Steel Guitar", "Jazz Guitar", "Clean Guitar", "Muted Guitar", "Overdrive Guitar", "Distortion Guitar", "Guitar Harmonics",
            "Acoustic Bass", "Finger Bass", "Pick Bass", "Fretless Bass", "Slap Bass 1", "Slap Bass 2", "Synth Bass 1", "Synth Bass 2",
            "Violin", "Viola", "Cello", "Contrabass", "Tremolo Strings", "Pizzicato Strings", "Orchestral Harp", "Timpani",
            "String Ensemble 1", "String Ensemble 2", "Synth Strings 1", "Synth Strings 2", "Choir Aahs", "Voice Oohs", "Synth Voice", "Orchestra Hit",
            "Trumpet", "Trombone", "Tuba", "Muted Trumpet", "French Horn", "Brass Section", "Synth Brass 1", "Synth Brass 2",
            "Soprano Sax", "Alto Sax", "Tenor Sax", "Baritone Sax", "Oboe", "English Horn", "Bassoon", "Clarinet",
            "Piccolo", "Flute", "Recorder", "Pan Flute", "Blown Bottle", "Shakuhachi", "Whistle", "Ocarina",
            "Square Lead", "Saw Lead", "Calliope Lead", "Chiff Lead", "Charang Lead", "Voice Lead", "Fifths Lead", "Bass + Lead",
            "Fantasia Pad", "Warm Pad", "Polysynth Pad", "Choir Pad", "Bowed Pad", "Metallic Pad", "Halo Pad", "Sweep Pad",
            "Rain FX", "Soundtrack FX", "Crystal FX", "Atmosphere FX", "Brightness FX", "Goblins FX", "Echoes FX", "Sci-fi FX",
            "Sitar", "Banjo", "Shamisen", "Koto", "Kalimba", "Bagpipe", "Fiddle", "Shanai",
            "Tinkle Bell", "Agogo", "Steel Drums", "Woodblock", "Taiko Drum", "Melodic Tom", "Synth Drum", "Reverse Cymbal",
            "Guitar Fret Noise", "Breath Noise", "Seashore", "Bird Tweet", "Telephone Ring", "Helicopter", "Applause", "Gunshot"
        };
        return (program >= 0 && program < 128) ? juce::String(names[program]) : juce::String{};
    }

    bool populateFromMidiFile(juce::MidiFile& midiFile, const juce::String& ext) {
        const short ppq = midiFile.getTimeFormat();
        if (ppq <= 0) { lastDiagnostic = "Unsupported MIDI time format (SMPTE instead of PPQ)."; return false; }

        std::vector<SectionMarker> markers;
        juce::StringArray markerLabelsSeen;
        std::vector<int> trackSections(static_cast<size_t>(midiFile.getNumTracks()), -1);
        int noteCount = 0;

        // Read global tempo, meter, track names and Yamaha SFF section markers.
        for (int t = 0; t < midiFile.getNumTracks(); ++t) {
            const auto* seq = midiFile.getTrack(t);
            if (seq == nullptr) continue;
            for (int i = 0; i < seq->getNumEvents(); ++i) {
                const auto& msg = seq->getEventPointer(i)->message;
                if (msg.isProgramChange()) {
                    const int channel = juce::jlimit(1, 16, msg.getChannel()) - 1;
                    const int program = msg.getProgramChangeNumber();
                    channelPrograms[static_cast<size_t>(channel)] = program;
                    channelInstrumentNames[static_cast<size_t>(channel)] = gmProgramName(program);
                } else if (msg.isTempoMetaEvent()) {
                    const double spq = msg.getTempoSecondsPerQuarterNote();
                    if (spq > 0.0) tempoBPM = juce::jlimit(20.0, 400.0, 60.0 / spq);
                } else if (msg.isTimeSignatureMetaEvent()) {
                    msg.getTimeSignatureInfo(timeSigNum, timeSigDen);
                } else if (msg.isTrackNameEvent()) {
                    SectionType section;
                    if (sectionFromLabel(msg.getTextFromTextMetaEvent(), section)) {
                        trackSections[static_cast<size_t>(t)] = static_cast<int>(section);
                        sections[static_cast<size_t>(section)].present = true;
                    }
                } else if (msg.isMetaEvent()) {
                    // Yamaha style section labels are normally MIDI Marker
                    // meta-events (0x06). Accept Text (0x01), Cue Point (0x07)
                    // and Track Name (0x03) too: several converters/exporters
                    // write the same labels using those text-bearing event types.
                    const int metaType = msg.getMetaEventType();
                    if (metaType == 0x01 || metaType == 0x03 || metaType == 0x06 || metaType == 0x07) {
                        const auto label = msg.getTextFromTextMetaEvent().trim();
                        if (label.isNotEmpty() && !markerLabelsSeen.contains(label)) markerLabelsSeen.add(label);
                        SectionType section;
                        if (sectionFromLabel(label, section)) {
                            markers.push_back({ msg.getTimeStamp(), section });
                            sections[static_cast<size_t>(section)].present = true;
                            if (metaType == 0x03)
                                trackSections[static_cast<size_t>(t)] = static_cast<int>(section);
                        }
                    }
                }
            }
        }

        std::stable_sort(markers.begin(), markers.end(), [](const auto& a, const auto& b) { return a.tick < b.tick; });
        // Multiple exporters can duplicate a marker at the same tick. Keep
        // only the last marker at that position, matching the actual section
        // boundary and avoiding zero-length phantom sections.
        if (!markers.empty()) {
            std::vector<SectionMarker> uniqueMarkers;
            for (size_t i = 0; i < markers.size();) {
                size_t j = i + 1;
                while (j < markers.size() && std::abs(markers[j].tick - markers[i].tick) < 0.0001) ++j;
                uniqueMarkers.push_back(markers[j - 1]);
                i = j;
            }
            markers.swap(uniqueMarkers);
        }
        const bool hasMarkers = !markers.empty();
        double midiEndTick = 0.0;
        for (int t = 0; t < midiFile.getNumTracks(); ++t) {
            if (const auto* seq = midiFile.getTrack(t))
                midiEndTick = juce::jmax(midiEndTick, seq->getEndTime());
        }
        const double markerBeatsPerBar = juce::jmax(1.0, static_cast<double>(timeSigNum) * 4.0 / juce::jmax(1, timeSigDen));
        for (size_t i = 0; i + 1 < markers.size(); ++i) {
            const double spanTicks = markers[i + 1].tick - markers[i].tick;
            if (spanTicks <= 0.0) continue;
            auto& part = sections[static_cast<size_t>(markers[i].section)];
            const int bars = juce::jlimit(1, 255, static_cast<int>(std::ceil((spanTicks / static_cast<double>(ppq)) / markerBeatsPerBar - 1.0e-9)));
            part.lengthBars = juce::jmax(part.lengthBars, bars);
        }
        if (!markers.empty()) {
            const auto& last = markers.back();
            if (midiEndTick > last.tick) {
                auto& part = sections[static_cast<size_t>(last.section)];
                const int bars = juce::jlimit(1, 255, static_cast<int>(std::ceil(((midiEndTick - last.tick) / static_cast<double>(ppq)) / markerBeatsPerBar - 1.0e-9)));
                part.lengthBars = juce::jmax(part.lengthBars, bars);
            }
        }
        bool hasTrackSectionNames = false;
        for (const int s : trackSections) if (s >= 0) { hasTrackSectionNames = true; break; }
        const bool isYamahaStyle = (detectedVendor == StyleVendor::Yamaha || ext == ".sty" || ext == ".prs" || ext == ".bcs" || ext == ".sst");

        if (!hasMarkers && !hasTrackSectionNames && isYamahaStyle) {
            lastDiagnostic = "Yamaha MIDI track loaded, but no recognized section markers were found. Text labels seen: "
                + (markerLabelsSeen.isEmpty() ? juce::String("<none>") : markerLabelsSeen.joinIntoString(" | "))
                + ". Expected markers such as Main A, Fill In AA, Intro A, Ending A.";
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
                section.present = true;
                StyleEvent ev;
                ev.beatOffset = juce::jmax(0.0, (tick - sectionStartTick) / static_cast<double>(ppq));
                ev.durationBeats = 0.25;
                ev.midiChannel = juce::jlimit(1, 16, msg.getChannel());
                ev.trackIndex = juce::jlimit(0, 15, ev.midiChannel - 1);
                ev.noteNumber = msg.getNoteNumber();
                ev.velocity = juce::jlimit(1, 127, static_cast<int>(msg.getVelocity()));
                // Preserve the actual MIDI gate length where a matching NoteOff
                // exists in this source track; otherwise retain a short safe gate.
                for (int j = i + 1; j < seq->getNumEvents(); ++j) {
                    const auto& later = seq->getEventPointer(j)->message;
                    if (later.getChannel() != msg.getChannel() || later.getNoteNumber() != msg.getNoteNumber()) continue;
                    if (later.isNoteOff() || (later.isNoteOn() && later.getVelocity() == 0)) {
                        const double gate = (later.getTimeStamp() - tick) / static_cast<double>(ppq);
                        if (gate > 0.0) ev.durationBeats = juce::jlimit(0.03, 32.0, gate);
                        break;
                    }
                }
                section.events.push_back(ev);
                ++noteCount;

                if (sectionEndTick > sectionStartTick) {
                    const int bars = juce::jlimit(1, 255, static_cast<int>(std::ceil(((sectionEndTick - sectionStartTick) / ppq) / beatsPerBar - 1.0e-9)));
                    section.lengthBars = juce::jmax(section.lengthBars, bars);
                }
            }
        }

        int detectedSections = 0;
        juce::StringArray names;
        for (int i = 0; i < kStyleSectionCount; ++i) {
            auto& sec = sections[static_cast<size_t>(i)];
            if (!sec.present && sec.events.empty()) continue;
            ++detectedSections;
            if (!sec.events.empty()) {
                const auto maxBeat = std::max_element(sec.events.begin(), sec.events.end(),
                    [](const StyleEvent& a, const StyleEvent& b) { return a.beatOffset < b.beatOffset; })->beatOffset;
                const int noteBars = juce::jlimit(1, 255, static_cast<int>(std::ceil((maxBeat + 0.001) / beatsPerBar)));
                sec.lengthBars = juce::jmax(sec.lengthBars, noteBars);
            }
            names.add(sectionDisplayName(static_cast<SectionType>(i)));
        }

        lastDiagnostic = "Loaded " + juce::String(noteCount) + " notes in " + juce::String(detectedSections) +
            " sections: " + names.joinIntoString(", ") + " (" + juce::String(markers.size()) + " recognized section markers; "
            + juce::String(markerLabelsSeen.size()) + " text labels inspected)";
        if (detectedSections == 0) {
            lastDiagnostic = "No recognized arranger sections were found in the MIDI data.";
            return false;
        }
        if (noteCount == 0)
            lastDiagnostic += ". Sections are marker-only / contain no NoteOn events.";
        return true;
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
