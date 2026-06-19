#pragma once

#include <array>
#include <cstdint>
#include <vector>
#include <juce_core/juce_core.h>

namespace formula
{

// Lane order also defines the MIDI channel each lane is rendered/exported on
// (channel = index + 1), so the preview synth and the multitrack exporter
// can route purely from MidiStepEvent without carrying lane info per-event.
enum class InstrumentLane : int
{
    Kick = 0,
    SnareClap,
    HiHat,
    Percussion,
    BassSub,
    BassMid,
    Pad,
    Chord,
    Melody,
    Count
};

inline int laneToMidiChannel (InstrumentLane lane) { return (int) lane + 1; }

inline const char* laneDisplayName (InstrumentLane lane)
{
    switch (lane)
    {
        case InstrumentLane::Kick:      return "Kick";
        case InstrumentLane::SnareClap: return "Snare/Clap";
        case InstrumentLane::HiHat:     return "Hi-Hat";
        case InstrumentLane::Percussion:return "Percussion";
        case InstrumentLane::BassSub:   return "Bass Sub";
        case InstrumentLane::BassMid:   return "Bass Mid";
        case InstrumentLane::Pad:       return "Pad";
        case InstrumentLane::Chord:     return "Chord";
        case InstrumentLane::Melody:    return "Melody";
        case InstrumentLane::Count:
        default:                        return "Unknown";
    }
}

struct MidiStepEvent
{
    int stepIndex = 0;                  // position on the grid, 0..stepsPerBar-1
    int8_t midiNote = 60;
    uint8_t velocity = 100;
    float microTimingOffsetSteps = 0.0f;  // swing/humanization, fraction of one grid step (+late / -early)
    float gateLengthInSteps = 1.0f;       // >1 lets chords/pads ring/overlap
    bool accent = false;
};

struct LanePattern
{
    InstrumentLane lane = InstrumentLane::Kick;
    int stepsPerBar = 16;
    std::vector<MidiStepEvent> events;    // sparse — only active hits
};

struct MidiPattern
{
    juce::String genreId;
    int rootMidiNote = 36;                // C1 in the Kick/Snare/HiHat sense (GM drum map)
    int stepsPerBar = 16;
    int bars = 1;
    double bpm = 124.0;
    uint64_t seed = 0;
    std::array<LanePattern, (size_t) InstrumentLane::Count> lanes;

    LanePattern& lane (InstrumentLane l)             { return lanes[(size_t) l]; }
    const LanePattern& lane (InstrumentLane l) const { return lanes[(size_t) l]; }
};

// Canonical step tables in this codebase are authored at 16-steps-per-bar
// resolution (matches how the genres were specced); this rescales a
// canonical 0-based step index onto whatever grid the user picked
// (8/16/32/64), so StyleProfile data never has to be duplicated per grid size.
inline int rescaleCanonicalStep (int canonicalStepOutOf16, int targetStepsPerBar)
{
    return (canonicalStepOutOf16 * targetStepsPerBar) / 16;
}

} // namespace formula
