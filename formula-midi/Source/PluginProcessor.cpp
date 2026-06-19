#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Export/MultitrackMidiExporter.h"

namespace formula
{

FormulaMidiAudioProcessor::FormulaMidiAudioProcessor()
    : AudioProcessor (BusesProperties()
                           .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                           .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
    request.genreId = GenreIds::minimalDeepTech;
    request.rootMidiNote = 36;
    request.scaleName = "Natural Minor";
    request.stepsPerBar = 16;
    request.bars = 1;
}

void FormulaMidiAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    sequencer.prepareToPlay (sampleRate);
    previewSynth.prepare (sampleRate, samplesPerBlock);
}

void FormulaMidiAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    juce::MidiBuffer generatedMidi;
    {
        const juce::ScopedLock sl (sequencerLock);
        sequencer.renderNextBlock (generatedMidi, buffer.getNumSamples());
    }

    previewSynth.renderNextBlock (buffer, generatedMidi, 0, buffer.getNumSamples());

    midiMessages.swapWith (generatedMidi);
}

juce::AudioProcessorEditor* FormulaMidiAudioProcessor::createEditor()
{
    return new FormulaMidiAudioProcessorEditor (*this);
}

void FormulaMidiAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    juce::ValueTree state ("FormulaMidiState");
    state.setProperty ("genreId", request.genreId, nullptr);
    state.setProperty ("rootMidiNote", request.rootMidiNote, nullptr);
    state.setProperty ("scaleName", request.scaleName, nullptr);
    state.setProperty ("stepsPerBar", request.stepsPerBar, nullptr);
    state.setProperty ("bars", request.bars, nullptr);

    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}

void FormulaMidiAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
    {
        auto state = juce::ValueTree::fromXml (*xml);
        request.genreId      = state.getProperty ("genreId", request.genreId).toString();
        request.rootMidiNote = state.getProperty ("rootMidiNote", request.rootMidiNote);
        request.scaleName    = state.getProperty ("scaleName", request.scaleName).toString();
        request.stepsPerBar  = state.getProperty ("stepsPerBar", request.stepsPerBar);
        request.bars         = state.getProperty ("bars", request.bars);
        resetGenerationLock();
    }
}

void FormulaMidiAudioProcessor::setGenreId (const juce::String& genreId)
{
    request.genreId = genreId;
    resetGenerationLock();
}

void FormulaMidiAudioProcessor::setRootMidiNote (int note)
{
    request.rootMidiNote = note;
    resetGenerationLock();
}

void FormulaMidiAudioProcessor::setScaleName (const juce::String& scaleName)
{
    request.scaleName = scaleName;
    resetGenerationLock();
}

void FormulaMidiAudioProcessor::setStepsPerBar (int steps)
{
    request.stepsPerBar = steps;
    resetGenerationLock();
}

void FormulaMidiAudioProcessor::setBars (int bars)
{
    request.bars = bars;
    resetGenerationLock();
}

void FormulaMidiAudioProcessor::resetGenerationLock()
{
    generationSession.onParametersChanged();
}

bool FormulaMidiAudioProcessor::generate()
{
    if (! generationSession.canGenerate())
        return false;

    const StyleProfile* style = StyleLibrary::find (request.genreId);
    if (style == nullptr)
        return false;

    MidiPattern pattern = generatorEngine.generate (request, *style, rng);

    {
        const juce::ScopedLock sl (patternLock);
        currentPattern = pattern;
    }

    {
        const juce::ScopedLock sl (sequencerLock);
        sequencer.setPattern (std::move (pattern));
    }

    generationSession.registerGeneration();
    return true;
}

MidiPattern FormulaMidiAudioProcessor::getCurrentPattern() const
{
    const juce::ScopedLock sl (patternLock);
    return currentPattern;
}

bool FormulaMidiAudioProcessor::exportCurrentPatternToFile (const juce::File& destination) const
{
    const auto pattern = getCurrentPattern();
    if (pattern.genreId.isEmpty())
        return false;

    auto midiFile = MultitrackMidiExporter::build (pattern);

    if (auto stream = destination.createOutputStream())
        return midiFile.writeTo (*stream);

    return false;
}

} // namespace formula

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new formula::FormulaMidiAudioProcessor();
}
