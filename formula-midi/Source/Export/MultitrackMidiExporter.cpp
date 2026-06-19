#include "MultitrackMidiExporter.h"

namespace formula
{

namespace
{
    constexpr short kTicksPerQuarterNote = 960;
}

juce::MidiFile MultitrackMidiExporter::build (const MidiPattern& pattern)
{
    juce::MidiFile file;
    file.setTicksPerQuarterNote (kTicksPerQuarterNote);

    const double stepsPerBeat = juce::jmax (1, pattern.stepsPerBar) / 4.0;   // 4/4
    const double ticksPerStep = (double) kTicksPerQuarterNote / juce::jmax (0.001, stepsPerBeat);

    juce::MidiMessageSequence tempoTrack;
    tempoTrack.addEvent (juce::MidiMessage::tempoMetaEvent ((int) std::round (60000000.0 / juce::jmax (1.0, pattern.bpm))));
    file.addTrack (tempoTrack);

    for (auto& lane : pattern.lanes)
    {
        juce::MidiMessageSequence track;
        const int channel = laneToMidiChannel (lane.lane);

        track.addEvent (juce::MidiMessage::textMetaEvent (3, laneDisplayName (lane.lane)));

        for (auto& ev : lane.events)
        {
            const double onStep = ev.stepIndex + (double) ev.microTimingOffsetSteps;
            const double offStep = onStep + juce::jmax (0.05f, ev.gateLengthInSteps);

            track.addEvent (juce::MidiMessage::noteOn (channel, ev.midiNote, ev.velocity), onStep * ticksPerStep);
            track.addEvent (juce::MidiMessage::noteOff (channel, ev.midiNote), offStep * ticksPerStep);
        }

        track.updateMatchedPairs();
        track.sort();
        file.addTrack (track);
    }

    return file;
}

} // namespace formula
