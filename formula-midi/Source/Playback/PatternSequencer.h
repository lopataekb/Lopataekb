#pragma once

#include <vector>
#include <juce_audio_basics/juce_audio_basics.h>
#include "../Engine/MidiPattern.h"

namespace formula
{

// Self-clocked from MidiPattern::bpm (not host transport yet — host
// tempo-sync is a follow-up once the engine/UI loop is proven out).
class PatternSequencer
{
public:
    void prepareToPlay (double newSampleRate);
    void setPattern (MidiPattern newPattern);

    void start() { playing = true; }
    void stop()  { playing = false; currentStepPosition = 0.0; }
    bool isPlaying() const noexcept { return playing; }

    void renderNextBlock (juce::MidiBuffer& outgoingMidi, int numSamples);

private:
    struct ScheduledEvent
    {
        double stepPosition;   // absolute step within one loop, [0, totalSteps)
        bool isNoteOn;
        int channel;
        int note;
        uint8_t velocity;
    };

    void rebuildSchedule();
    double samplesPerStep() const;

    MidiPattern pattern;
    std::vector<ScheduledEvent> schedule;   // sorted ascending by stepPosition
    double sampleRate = 44100.0;
    double currentStepPosition = 0.0;
    bool playing = false;
};

} // namespace formula
