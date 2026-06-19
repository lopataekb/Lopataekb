#include "PreviewSynthEngine.h"
#include <cmath>

namespace formula
{

bool FormulaVoice::canPlaySound (juce::SynthesiserSound* sound)
{
    return dynamic_cast<LaneSound*> (sound) != nullptr;
}

void FormulaVoice::startNote (int midiNoteNumber, float velocity, juce::SynthesiserSound* sound, int /*pitchWheel*/)
{
    if (auto* laneSound = dynamic_cast<LaneSound*> (sound))
        currentLane = laneSound->lane;

    noteFreqHz = juce::MidiMessage::getMidiNoteInHertz (midiNoteNumber);
    level = velocity;
    phase = 0.0;
    ageInSamples = 0.0;
    tailOff = 1.0;
    isTailingOff = false;
    active = true;
}

void FormulaVoice::stopNote (float /*velocity*/, bool allowTailOff)
{
    if (allowTailOff)
    {
        isTailingOff = true;
    }
    else
    {
        clearCurrentNote();
        active = false;
    }
}

void FormulaVoice::renderNextBlock (juce::AudioBuffer<float>& outputBuffer, int startSample, int numSamples)
{
    if (! active)
        return;

    const double sr = juce::jmax (1.0, getSampleRate());
    const bool isPercussive = currentLane == InstrumentLane::Kick
                            || currentLane == InstrumentLane::SnareClap
                            || currentLane == InstrumentLane::HiHat
                            || currentLane == InstrumentLane::Percussion;

    for (int i = 0; i < numSamples; ++i)
    {
        float sample = 0.0f;

        if (currentLane == InstrumentLane::Kick)
        {
            const double pitchEnvHz = juce::jmax (35.0, 150.0 * std::exp (-ageInSamples / (sr * 0.05)));
            phase += pitchEnvHz / sr;
            phase -= std::floor (phase);
            const float amp = (float) std::exp (-ageInSamples / (sr * 0.25));
            sample = (float) std::sin (juce::MathConstants<double>::twoPi * phase) * amp;
        }
        else if (isPercussive)
        {
            const double decaySeconds = currentLane == InstrumentLane::HiHat ? 0.05 : 0.12;
            const float amp = (float) std::exp (-ageInSamples / (sr * decaySeconds));
            sample = (random.nextFloat() * 2.0f - 1.0f) * amp;
        }
        else // tonal lanes: BassSub, BassMid, Pad, Chord, Melody
        {
            phase += noteFreqHz / sr;
            phase -= std::floor (phase);

            float envelope;
            if (isTailingOff)
            {
                tailOff -= 1.0 / (sr * 0.15);
                envelope = (float) juce::jmax (0.0, tailOff);
            }
            else
            {
                envelope = (float) juce::jmin (1.0, ageInSamples / (sr * 0.01));
            }

            sample = (float) std::sin (juce::MathConstants<double>::twoPi * phase) * envelope;
        }

        sample *= level;

        for (int ch = 0; ch < outputBuffer.getNumChannels(); ++ch)
            outputBuffer.addSample (ch, startSample + i, sample);

        ageInSamples += 1.0;

        if (isTailingOff && tailOff <= 0.0)
        {
            clearCurrentNote();
            active = false;
            break;
        }

        if (isPercussive && ageInSamples > sr * 0.4)
        {
            clearCurrentNote();
            active = false;
            break;
        }
    }
}

void PreviewSynthEngine::prepare (double sampleRate, int /*samplesPerBlockExpected*/)
{
    synth.clearVoices();
    synth.clearSounds();

    for (int i = 0; i < (int) InstrumentLane::Count; ++i)
        synth.addSound (new LaneSound ((InstrumentLane) i));

    for (int i = 0; i < 16; ++i)
        synth.addVoice (new FormulaVoice());

    synth.setCurrentPlaybackSampleRate (sampleRate);
}

void PreviewSynthEngine::renderNextBlock (juce::AudioBuffer<float>& buffer, const juce::MidiBuffer& midiToPlay, int startSample, int numSamples)
{
    synth.renderNextBlock (buffer, midiToPlay, startSample, numSamples);
}

} // namespace formula
