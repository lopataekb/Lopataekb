#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include "../Engine/MidiPattern.h"

namespace formula
{

// One LaneSound per InstrumentLane, keyed off the MIDI channel convention
// from laneToMidiChannel() — lets a single juce::Synthesiser voice pool
// render all nine lanes without per-lane Synthesiser instances.
class LaneSound : public juce::SynthesiserSound
{
public:
    explicit LaneSound (InstrumentLane laneIn) : lane (laneIn) {}
    bool appliesToNote (int) override { return true; }
    bool appliesToChannel (int midiChannel) override { return midiChannel == laneToMidiChannel (lane); }

    const InstrumentLane lane;
};

// Cheap synthesis stand-in for "hit Play, hear it instantly": pitch-enveloped
// sine for Kick, filtered-noise bursts for Snare/Hat/Percussion, plain sine
// with a short ADSR for the tonal lanes (Bass/Pad/Chord/Melody). Not meant
// to sound production-ready — it's an audition tool, not the final voice.
class FormulaVoice : public juce::SynthesiserVoice
{
public:
    using juce::SynthesiserVoice::renderNextBlock;   // double-precision overload unused, not hidden

    bool canPlaySound (juce::SynthesiserSound* sound) override;
    void startNote (int midiNoteNumber, float velocity, juce::SynthesiserSound* sound, int pitchWheel) override;
    void stopNote (float velocity, bool allowTailOff) override;
    void pitchWheelMoved (int) override {}
    void controllerMoved (int, int) override {}
    void renderNextBlock (juce::AudioBuffer<float>& outputBuffer, int startSample, int numSamples) override;

private:
    InstrumentLane currentLane = InstrumentLane::Kick;
    double noteFreqHz = 440.0;
    float level = 0.0f;
    double phase = 0.0;
    double ageInSamples = 0.0;
    double tailOff = 1.0;
    bool isTailingOff = false;
    bool active = false;
    juce::Random random;
};

class PreviewSynthEngine
{
public:
    void prepare (double sampleRate, int samplesPerBlockExpected);
    void renderNextBlock (juce::AudioBuffer<float>& buffer, const juce::MidiBuffer& midiToPlay, int startSample, int numSamples);

private:
    juce::Synthesiser synth;
};

} // namespace formula
