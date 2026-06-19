#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

namespace formula
{

// Minimal interim editor: enough to exercise Generate/Play/Stop end-to-end.
// The full dark neo-minimalist UI (genre tree, key/scale/steps selectors,
// drag-and-drop export zone) is a follow-up once the engine pipeline below
// it is proven out.
class FormulaMidiAudioProcessorEditor : public juce::AudioProcessorEditor,
                                         private juce::Timer
{
public:
    explicit FormulaMidiAudioProcessorEditor (FormulaMidiAudioProcessor&);
    ~FormulaMidiAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void updateGenerationLabel();

    FormulaMidiAudioProcessor& processor;

    juce::TextButton generateButton { "Generate" };
    juce::TextButton playButton     { "Play" };
    juce::TextButton stopButton     { "Stop" };
    juce::Label generationsLabel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FormulaMidiAudioProcessorEditor)
};

} // namespace formula
