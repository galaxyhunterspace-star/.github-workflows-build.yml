#pragma once
#include <juce_core/juce_core.h>
#include <set>
#include <array>

enum class ChordRecognitionMode {
    Fingered = 0,
    OneFinger,
    FullKeyboard
};

struct DetectedChord {
    bool valid = false;
    int root = 0;
    int bass = 0;
    juce::String name = "-";
};

class ChordDetector {
public:
    DetectedChord detect(const std::set<int>& notes, ChordRecognitionMode = ChordRecognitionMode::Fingered) const {
        DetectedChord out;
        if (notes.empty()) return out;

        const int lowest = *notes.begin();
        out.root = ((lowest % 12) + 12) % 12;
        out.bass = out.root;
        out.valid = true;

        std::array<bool, 12> pc{};
        for (int n : notes)
            pc[static_cast<size_t>(((n % 12) + 12) % 12)] = true;

        static constexpr const char* names[12] = {
            "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B"
        };
        const juce::String rootName = names[out.root];

        if (notes.size() == 1) {
            out.name = rootName;
            return out;
        }

        const bool hasMin3 = pc[static_cast<size_t>((out.root + 3) % 12)];
        const bool hasMaj3 = pc[static_cast<size_t>((out.root + 4) % 12)];
        const bool hasDim5 = pc[static_cast<size_t>((out.root + 6) % 12)];
        const bool hasMin7 = pc[static_cast<size_t>((out.root + 10) % 12)];

        if (hasMaj3 && hasMin7) out.name = rootName + "7";
        else if (hasMin3 && hasMin7) out.name = rootName + "m7";
        else if (hasMin3 && hasDim5) out.name = rootName + "dim";
        else if (hasMin3) out.name = rootName + "m";
        else out.name = rootName;

        return out;
    }
};
