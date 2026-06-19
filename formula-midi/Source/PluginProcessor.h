#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "Engine/MidiGeneratorEngine.h"
#include "Engine/GenerationSession.h"
#include "Engine/StyleLibrary.h"
#include "Playback/PatternSequencer.h"
#include "Playback/PreviewSynthEngine.h"

namespace formula
{

class FormulaMidiAudioProcessor : public juce::AudioProcessor
{
public:
    FormulaMidiAudioProcessor();
    ~FormulaMidiAudioProcessor() override = default;

    using AudioProcessor::processBlock;   // double-precision overload unused, not hidden

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override { return true; }
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Formula midi by Matematica"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return true; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // --- Generation request, set from the editor (message thread) ---
    void setGenreId (const juce::String& genreId);
    void setRootMidiNote (int note);
    void setScaleName (const juce::String& scaleName);
    void setStepsPerBar (int steps);
    void setBars (int bars);

    const GenerationRequest& getRequest() const noexcept { return request; }

    // Returns false if the 12-generation token cap blocks a new hit, or if
    // the requested genre isn't implemented in StyleLibrary yet.
    bool generate();
    GenerationSession& getGenerationSession() noexcept { return generationSession; }

    void play() { sequencer.start(); }
    void stop() { sequencer.stop(); }
    bool isPlaying() const noexcept { return sequencer.isPlaying(); }

    // Safe to call from the message thread (e.g. a drag-and-drop export gesture).
    MidiPattern getCurrentPattern() const;
    bool exportCurrentPatternToFile (const juce::File& destination) const;

private:
    void resetGenerationLock();

    GenerationRequest request;
    MidiGeneratorEngine generatorEngine;
    GenerationSession generationSession;
    juce::Random rng;

    PatternSequencer sequencer;
    PreviewSynthEngine previewSynth;

    // PatternSequencer isn't internally synchronized; setPattern() (message
    // thread, on Generate) and renderNextBlock() (audio thread) would
    // otherwise race. A CriticalSection is a simple v0 safety net — swap for
    // a lock-free double buffer if this ever shows up under tight deadlines.
    juce::CriticalSection sequencerLock;

    juce::CriticalSection patternLock;
    MidiPattern currentPattern;   // guarded by patternLock; latest generated snapshot

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FormulaMidiAudioProcessor)
};

} // namespace formula
