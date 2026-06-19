#include "ScaleQuantizer.h"

namespace formula::Scales
{

const Scale& major()
{
    static const Scale s { "Major", { 0, 2, 4, 5, 7, 9, 11 } };
    return s;
}

const Scale& naturalMinor()
{
    static const Scale s { "Natural Minor", { 0, 2, 3, 5, 7, 8, 10 } };
    return s;
}

const Scale& dorian()
{
    static const Scale s { "Dorian", { 0, 2, 3, 5, 7, 9, 10 } };
    return s;
}

const Scale& phrygian()
{
    static const Scale s { "Phrygian", { 0, 1, 3, 5, 7, 8, 10 } };
    return s;
}

const Scale& aeolian()
{
    // Same intervals as natural minor, kept distinct because the genre
    // matrix refers to "Aeolian" explicitly (dub techno's default mode).
    static const Scale s { "Aeolian", { 0, 2, 3, 5, 7, 8, 10 } };
    return s;
}

const Scale* findByName (const juce::String& name)
{
    if (name.equalsIgnoreCase ("Major"))         return &major();
    if (name.equalsIgnoreCase ("Natural Minor"))  return &naturalMinor();
    if (name.equalsIgnoreCase ("Dorian"))         return &dorian();
    if (name.equalsIgnoreCase ("Phrygian"))       return &phrygian();
    if (name.equalsIgnoreCase ("Aeolian"))        return &aeolian();
    return nullptr;
}

} // namespace formula::Scales
