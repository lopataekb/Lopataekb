#pragma once

#include <vector>
#include <juce_core/juce_core.h>

namespace formula
{

// Semitone intervals from the root, ascending, first entry must be 0.
struct Scale
{
    juce::String name;
    std::vector<int> intervals;

    // degree may be negative or exceed the scale length; wraps across octaves.
    int degreeToSemitone (int degree) const
    {
        const int size = (int) intervals.size();
        const int octave = (degree >= 0 ? degree / size : -((-degree + size - 1) / size));
        const int index = degree - octave * size;
        return octave * 12 + intervals[(size_t) index];
    }
};

namespace Scales
{
    const Scale& major();
    const Scale& naturalMinor();
    const Scale& dorian();
    const Scale& phrygian();
    const Scale& aeolian();

    const Scale* findByName (const juce::String& name);
}

} // namespace formula
