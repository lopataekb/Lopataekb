#pragma once

#include <juce_core/juce_core.h>
#include "MidiPattern.h"
#include "StyleProfile.h"
#include "HarmonicContext.h"

namespace formula
{

struct GenerationRequest
{
    juce::String genreId;
    int rootMidiNote = 36;            // bass-register root; tonal lanes add their own octave offsets
    juce::String scaleName = "Natural Minor";
    int stepsPerBar = 16;
    int bars = 1;
};

struct GenerationContext
{
    int stepsPerBar;
    int bars;
};

// Reads StyleProfile data only — adding a new genre/sub-style never requires
// touching this class, just a new entry in StyleLibrary.
class MidiGeneratorEngine
{
public:
    MidiPattern generate (const GenerationRequest& request, const StyleProfile& style, juce::Random& rng);

private:
    LanePattern generateKick    (const StyleProfile&, const GenerationContext&, juce::Random&);
    LanePattern generateHiHat   (const StyleProfile&, const GenerationContext&, juce::Random&);
    LanePattern generateBassSub (const StyleProfile&, const GenerationContext&, const HarmonicContext&, const LanePattern& kick);
    LanePattern generateChord   (const StyleProfile&, const GenerationContext&, const HarmonicContext&);

    // Kept distinct per lane (rather than one generic empty-pattern helper
    // called inline) so each missing generator is independently greppable
    // and swappable for a real implementation later.
    LanePattern generateStub (InstrumentLane lane, int stepsPerBar) const;
};

} // namespace formula
