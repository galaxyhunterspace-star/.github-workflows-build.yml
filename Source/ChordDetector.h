#pragma once
#include <juce_core/juce_core.h>
#include <set>
#include <array>

enum class ChordRecognitionMode {
    Fingered = 0,
    OneFinger = 1,
    FullKeyboard = 2,
    MultiFinger = 3,
    FingeredOnBass = 4
};

struct DetectedChord {
    bool valid = false;
    int root = 0;
    int bass = 0;
    juce::String name = "-";
};

class ChordDetector {
public:
    DetectedChord detect(const std::set<int>& notes, ChordRecognitionMode mode = ChordRecognitionMode::Fingered) const {
        DetectedChord out;
        if (notes.empty()) return out;

        static constexpr const char* names[12] = {
            "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B"
        };

        const int lowest = *notes.begin();
        out.bass = ((lowest % 12) + 12) % 12;
        out.valid = true;

        std::array<bool, 12> pc{};
        for (int n : notes)
            pc[static_cast<size_t>(((n % 12) + 12) % 12)] = true;

        if (mode == ChordRecognitionMode::OneFinger || notes.size() == 1) {
            out.root = out.bass;
            out.name = names[out.root];
            return out;
        }

        auto hasInterval = [&](int root, int interval) -> bool {
            return pc[static_cast<size_t>((root + interval) % 12)];
        };

        struct Candidate {
            int root = 0;
            int score = -100;
            juce::String suffix;
        };
        Candidate best;

        for (int r = 0; r < 12; ++r) {
            if (!pc[static_cast<size_t>(r)]) continue;
            int score = 0;
            juce::String suffix;

            const bool m3 = hasInterval(r, 3);
            const bool M3 = hasInterval(r, 4);
            const bool P4 = hasInterval(r, 5);
            const bool d5 = hasInterval(r, 6);
            const bool P5 = hasInterval(r, 7);
            const bool A5 = hasInterval(r, 8);
            const bool m7 = hasInterval(r, 10);
            const bool M7 = hasInterval(r, 11);

            if (M3 && P5 && M7)      { score = 100; suffix = "maj7"; }
            else if (M3 && P5 && m7) { score = 95;  suffix = "7"; }
            else if (m3 && P5 && m7) { score = 95;  suffix = "m7"; }
            else if (m3 && d5 && m7) { score = 90;  suffix = "m7b5"; }
            else if (m3 && P5)       { score = 80;  suffix = "m"; }
            else if (M3 && P5)       { score = 80;  suffix = ""; }
            else if (m3 && d5)       { score = 75;  suffix = "dim"; }
            else if (M3 && A5)       { score = 75;  suffix = "aug"; }
            else if (P4 && P5)       { score = 60;  suffix = "sus4"; }
            else if (hasInterval(r, 2) && P5) { score = 60; suffix = "sus2"; }
            else if (M3)             { score = 50;  suffix = ""; }
            else if (m3)             { score = 50;  suffix = "m"; }
            else                     { score = 10;  suffix = ""; }

            if (r == out.bass) score += 15;
            if (score > best.score) {
                best.root = r;
                best.score = score;
                best.suffix = suffix;
            }
        }

        out.root = best.root;
        out.name = juce::String(names[out.root]) + best.suffix;
        // Fingered On Bass explicitly preserves the lowest held note as the slash bass.
        // Fingered/MultiFinger also display inversions when a non-root bass is detected.
        if ((mode == ChordRecognitionMode::FingeredOnBass || out.bass != out.root) &&
            out.bass != out.root && best.score >= 50)
            out.name += "/" + juce::String(names[out.bass]);

        return out;
    }
};
