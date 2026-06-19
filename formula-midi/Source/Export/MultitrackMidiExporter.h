#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include "../Engine/MidiPattern.h"

namespace formula
{

// Renders a MidiPattern into a juce::MidiFile with one named track per
// InstrumentLane (plus a tempo track), so dropping the exported file into a
// DAW unfolds into separate per-instrument tracks rather than one merged
// multi-channel track.
class MultitrackMidiExporter
{
public:
    static juce::MidiFile build (const MidiPattern& pattern);
};

} // namespace formula
