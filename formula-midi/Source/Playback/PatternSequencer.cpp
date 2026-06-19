#include "PatternSequencer.h"
#include <algorithm>
#include <cmath>

namespace formula
{

void PatternSequencer::prepareToPlay (double newSampleRate)
{
    sampleRate = newSampleRate;
}

void PatternSequencer::setPattern (MidiPattern newPattern)
{
    pattern = std::move (newPattern);
    currentStepPosition = 0.0;
    rebuildSchedule();
}

double PatternSequencer::samplesPerStep() const
{
    const double stepsPerBeat = juce::jmax (1, pattern.stepsPerBar) / 4.0;   // 4/4, e.g. 16 steps/bar = 16th notes
    const double samplesPerBeat = sampleRate * 60.0 / juce::jmax (1.0, pattern.bpm);
    return samplesPerBeat / juce::jmax (0.001, stepsPerBeat);
}

void PatternSequencer::rebuildSchedule()
{
    schedule.clear();

    for (auto& lane : pattern.lanes)
    {
        const int channel = laneToMidiChannel (lane.lane);

        for (auto& ev : lane.events)
        {
            const double onStep = ev.stepIndex + (double) ev.microTimingOffsetSteps;
            const double offStep = onStep + juce::jmax (0.05f, ev.gateLengthInSteps);

            schedule.push_back ({ onStep, true, channel, ev.midiNote, ev.velocity });
            schedule.push_back ({ offStep, false, channel, ev.midiNote, 0 });
        }
    }

    std::sort (schedule.begin(), schedule.end(),
               [] (const ScheduledEvent& a, const ScheduledEvent& b) { return a.stepPosition < b.stepPosition; });
}

void PatternSequencer::renderNextBlock (juce::MidiBuffer& outgoingMidi, int numSamples)
{
    if (! playing || schedule.empty())
        return;

    const double stepLengthSamples = samplesPerStep();
    if (stepLengthSamples <= 0.0)
        return;

    const int totalSteps = juce::jmax (1, pattern.stepsPerBar * pattern.bars);
    double remainingSamples = (double) numSamples;
    int samplesConsumedSoFar = 0;

    while (remainingSamples > 0.0)
    {
        const double stepsUntilLoopEnd = totalSteps - currentStepPosition;
        const double samplesUntilLoopEnd = stepsUntilLoopEnd * stepLengthSamples;
        const double samplesThisChunk = juce::jmin (remainingSamples, samplesUntilLoopEnd);
        const double chunkStepLength = samplesThisChunk / stepLengthSamples;
        const double chunkStartStep = currentStepPosition;
        const double chunkEndStep = chunkStartStep + chunkStepLength;

        for (auto& evt : schedule)
        {
            if (evt.stepPosition >= chunkStartStep && evt.stepPosition < chunkEndStep)
            {
                const double stepsIntoChunk = evt.stepPosition - chunkStartStep;
                const int samplePos = juce::jlimit (0, numSamples - 1,
                                          samplesConsumedSoFar + (int) std::round (stepsIntoChunk * stepLengthSamples));

                if (evt.isNoteOn)
                    outgoingMidi.addEvent (juce::MidiMessage::noteOn (evt.channel, evt.note, evt.velocity), samplePos);
                else
                    outgoingMidi.addEvent (juce::MidiMessage::noteOff (evt.channel, evt.note), samplePos);
            }
        }

        currentStepPosition = chunkEndStep;
        samplesConsumedSoFar += (int) std::round (samplesThisChunk);
        remainingSamples -= samplesThisChunk;

        if (currentStepPosition >= (double) totalSteps - 1.0e-6)
            currentStepPosition = 0.0;
    }
}

} // namespace formula
