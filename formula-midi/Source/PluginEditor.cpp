#include "PluginEditor.h"

namespace formula
{

FormulaMidiAudioProcessorEditor::FormulaMidiAudioProcessorEditor (FormulaMidiAudioProcessor& p)
    : juce::AudioProcessorEditor (&p), processor (p)
{
    addAndMakeVisible (generateButton);
    addAndMakeVisible (playButton);
    addAndMakeVisible (stopButton);
    addAndMakeVisible (generationsLabel);

    generationsLabel.setJustificationType (juce::Justification::centred);
    updateGenerationLabel();

    generateButton.onClick = [this]
    {
        processor.generate();
        updateGenerationLabel();
    };

    playButton.onClick = [this] { processor.play(); };
    stopButton.onClick = [this] { processor.stop(); };

    setSize (360, 200);
    startTimerHz (10);
}

FormulaMidiAudioProcessorEditor::~FormulaMidiAudioProcessorEditor()
{
    stopTimer();
}

void FormulaMidiAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff181818));
}

void FormulaMidiAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced (16);
    generateButton.setBounds (area.removeFromTop (48));
    area.removeFromTop (8);
    generationsLabel.setBounds (area.removeFromTop (24));
    area.removeFromTop (16);

    auto transport = area.removeFromTop (40);
    playButton.setBounds (transport.removeFromLeft (transport.getWidth() / 2).reduced (4, 0));
    stopButton.setBounds (transport.reduced (4, 0));
}

void FormulaMidiAudioProcessorEditor::timerCallback()
{
    updateGenerationLabel();
}

void FormulaMidiAudioProcessorEditor::updateGenerationLabel()
{
    auto& session = processor.getGenerationSession();
    generationsLabel.setText (juce::String (session.remaining()) + " / " + juce::String (session.maxGenerations()) + " generations left",
                               juce::dontSendNotification);
}

} // namespace formula
