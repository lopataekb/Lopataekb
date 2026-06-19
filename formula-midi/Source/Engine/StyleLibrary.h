#pragma once

#include <juce_core/juce_core.h>
#include "StyleProfile.h"

namespace formula
{

// Genre Matrix IDs implemented so far. Extend StyleLibrary::all() to add
// more sub-styles — the generator engine itself never branches on genre,
// it only reads StyleProfile data.
namespace GenreIds
{
    static const juce::String minimalDeepTech = "house.minimalDeepTech";
    static const juce::String dubTechno       = "techno.dub";
}

namespace StyleLibrary
{
    const StyleProfile& minimalDeepTech();
    const StyleProfile& dubTechno();

    // Returns nullptr if the id isn't implemented yet.
    const StyleProfile* find (const juce::String& genreId);
}

} // namespace formula
