#pragma once

#include <vector>
#include <juce_core/juce_core.h>

namespace formula
{

// Bass Sub idiom: minimal/deep-tech retriggers the sub right after each kick
// (emulates sidechain pumping rhythmically); dub techno holds one sustained
// drone note across the whole harmonic-rhythm unit.
enum class BassInterlockMode { PumpingRetrigger, SustainedDrone };

enum class ChordVoicingStyle { ShortStabs, RingingWash };

// All step positions in this struct are authored at 16-steps-per-bar
// resolution and rescaled by the engine to the user's chosen grid
// (see rescaleCanonicalStep in MidiPattern.h).
struct StyleProfile
{
    juce::String id;
    juce::String displayName;
    double defaultBpm = 124.0;

    // --- Kick ---
    std::vector<int> kickCanonicalSteps { 0, 4, 8, 12 };   // four-on-the-floor
    float kickDropProbability = 0.0f;        // chance per bar to omit a candidate hit
    int kickDropCandidateStep = -1;          // -1 = no droppable step
    int kickVelocityBase = 108;
    int kickVelocityJitter = 6;
    std::vector<int> kickAccentCanonicalSteps {};  // e.g. beats 1 & 3 louder than 2 & 4
    int kickAccentVelocityBoost = 0;

    // --- Hi-Hat ---
    std::vector<int> hatPrimaryCanonicalSteps { 2, 6, 10, 14 };  // off-8ths
    float hatSwingFractionOfStep = 0.0f;      // positive = late/lazy feel
    std::vector<int> hatTextureCanonicalSteps {};  // sparse low-velocity fill
    float hatTextureProbability = 0.0f;
    int hatTextureVelocity = 50;
    float hatRatchetProbability = 0.0f;       // chance of a roll on the last step

    // --- Bass Sub ---
    BassInterlockMode subInterlock = BassInterlockMode::SustainedDrone;

    // --- Chord ---
    std::vector<int> chordCanonicalSteps { 2 };
    float chordGateLengthInSteps = 1.0f;       // >1 = overlapping/ringing (dub wash)
    std::vector<int> chordIntervalsFromRoot { 0, 3, 7, 10 };  // minor7 default
    float harmonicChangeRateBarsPerChord = 1.0f;

    ChordVoicingStyle chordVoicing = ChordVoicingStyle::ShortStabs;
};

} // namespace formula
