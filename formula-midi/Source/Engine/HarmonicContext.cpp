#include "HarmonicContext.h"
#include <juce_core/juce_core.h>

namespace formula
{

HarmonicContext HarmonicContext::build (int rootMidiNote,
                                         const Scale& scale,
                                         const std::vector<int>& chordIntervalsFromRoot,
                                         float harmonicChangeRateBarsPerChord,
                                         int totalBars)
{
    HarmonicContext ctx;
    ctx.rootMidiNote = rootMidiNote;
    ctx.scale = scale;

    const int chordLengthBars = juce::jmax (1, (int) std::round (harmonicChangeRateBarsPerChord));

    for (int bar = 0; bar < totalBars; bar += chordLengthBars)
    {
        ChordEvent chord;
        chord.startBar = bar;
        chord.lengthBars = juce::jmin (chordLengthBars, totalBars - bar);
        chord.rootMidiNote = rootMidiNote;  // both genre profiles implemented so far stay on the I (root) degree
        chord.intervalsFromRoot = chordIntervalsFromRoot;
        ctx.progression.push_back (chord);
    }

    if (ctx.progression.empty())
    {
        ChordEvent chord;
        chord.startBar = 0;
        chord.lengthBars = juce::jmax (1, totalBars);
        chord.rootMidiNote = rootMidiNote;
        chord.intervalsFromRoot = chordIntervalsFromRoot;
        ctx.progression.push_back (chord);
    }

    return ctx;
}

} // namespace formula
