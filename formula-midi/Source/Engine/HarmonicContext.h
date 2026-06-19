#pragma once

#include <vector>
#include <juce_core/juce_core.h>
#include "ScaleQuantizer.h"

namespace formula
{

struct ChordEvent
{
    int startBar = 0;
    int lengthBars = 1;
    int rootMidiNote = 36;
    std::vector<int> intervalsFromRoot;   // voicing, e.g. {0,3,7,10} = minor7
};

// Shared key/scale/progression state so Bass/Pad/Chord/Melody generators
// never clash harmonically with each other.
struct HarmonicContext
{
    int rootMidiNote = 36;
    Scale scale;
    std::vector<ChordEvent> progression;

    const ChordEvent& chordAtBar (int bar) const
    {
        for (auto& c : progression)
            if (bar >= c.startBar && bar < c.startBar + c.lengthBars)
                return c;
        return progression.front();
    }

    static HarmonicContext build (int rootMidiNote,
                                   const Scale& scale,
                                   const std::vector<int>& chordIntervalsFromRoot,
                                   float harmonicChangeRateBarsPerChord,
                                   int totalBars);
};

} // namespace formula
