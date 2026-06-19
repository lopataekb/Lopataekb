#include "StyleLibrary.h"

namespace formula::StyleLibrary
{

const StyleProfile& minimalDeepTech()
{
    static const StyleProfile p = [] {
        StyleProfile s;
        s.id = GenreIds::minimalDeepTech;
        s.displayName = "Minimal / Deep Tech";
        s.defaultBpm = 124.0;

        // Kick: locked to grid, no swing — the groove lives in the hats.
        s.kickCanonicalSteps = { 0, 4, 8, 12 };
        s.kickAccentCanonicalSteps = { 0, 8 };   // beats 1 & 3 slightly louder than 2 & 4
        s.kickAccentVelocityBoost = 8;
        s.kickVelocityBase = 104;
        s.kickVelocityJitter = 6;
        s.kickDropCandidateStep = 8;              // beat 3
        s.kickDropProbability = 0.125f;           // ~1-in-8 bars, a breathing variation

        // Hi-Hat: the genre's signature — swung off-beat "chick" hats plus a
        // sparse low-velocity texture layer, with occasional end-of-bar ratchets.
        s.hatPrimaryCanonicalSteps = { 2, 6, 10, 14 };
        s.hatSwingFractionOfStep = 0.12f;
        s.hatTextureCanonicalSteps = { 1, 3, 5, 7, 9, 11, 13, 15 };
        s.hatTextureProbability = 0.35f;
        s.hatTextureVelocity = 50;
        s.hatRatchetProbability = 0.15f;

        // Bass Sub: retriggered right after each kick hit to emulate
        // sidechain pumping rhythmically rather than via volume automation.
        s.subInterlock = BassInterlockMode::PumpingRetrigger;

        // Chord: short plucky stabs on syncopated upbeats, rootless minor7.
        s.chordCanonicalSteps = { 6, 14 };         // "and of 2", "and of 4"
        s.chordGateLengthInSteps = 0.5f;
        s.chordIntervalsFromRoot = { 0, 3, 7, 10 };  // minor7
        s.harmonicChangeRateBarsPerChord = 2.0f;
        s.chordVoicing = ChordVoicingStyle::ShortStabs;

        return s;
    }();
    return p;
}

const StyleProfile& dubTechno()
{
    static const StyleProfile p = [] {
        StyleProfile s;
        s.id = GenreIds::dubTechno;
        s.displayName = "Dub Techno";
        s.defaultBpm = 122.0;

        // Kick: metronomic, occasionally dropping beat 3 for the loping,
        // one-drop-adjacent pulse idiomatic to the genre.
        s.kickCanonicalSteps = { 0, 4, 8, 12 };
        s.kickVelocityBase = 100;
        s.kickVelocityJitter = 3;              // deliberate, not "human-sloppy"
        s.kickDropCandidateStep = 8;            // beat 3
        s.kickDropProbability = 0.25f;          // ~1-in-4 bars

        // Hi-Hat: sparse — the rhythmic interest lives in the chord wash,
        // not the hats. No ratchets; busyness fights the spaciousness.
        s.hatPrimaryCanonicalSteps = { 4, 12 };  // "2" and "4" 8th-offbeats
        s.hatSwingFractionOfStep = 0.0f;
        s.hatTextureCanonicalSteps = {};
        s.hatTextureProbability = 0.0f;
        s.hatRatchetProbability = 0.0f;

        // Bass Sub: continuous drone held across the whole harmonic-rhythm
        // unit, not kick-synced — the key structural difference from
        // Minimal/Deep Tech's pumping sub.
        s.subInterlock = BassInterlockMode::SustainedDrone;

        // Chord: the signature voice. Off-beat dub/reggae-style "skank" on
        // every off-8th, with gate length longer than the inter-onset
        // interval so consecutive hits overlap — read through a slow-release
        // preview patch this reads as a delay/reverb wash with no actual
        // delay effect applied. Harmony moves glacially by design.
        s.chordCanonicalSteps = { 2, 6, 10, 14 };
        s.chordGateLengthInSteps = 6.0f;          // overlapping/ringing
        s.chordIntervalsFromRoot = { 0, 3, 7, 10 };  // minor7
        s.harmonicChangeRateBarsPerChord = 8.0f;    // 1 chord per 8 bars
        s.chordVoicing = ChordVoicingStyle::RingingWash;

        return s;
    }();
    return p;
}

const StyleProfile* find (const juce::String& genreId)
{
    if (genreId == GenreIds::minimalDeepTech) return &minimalDeepTech();
    if (genreId == GenreIds::dubTechno)       return &dubTechno();
    return nullptr;
}

} // namespace formula::StyleLibrary
