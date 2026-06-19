cmake_minimum_required(VERSION 3.22)

project(FormulaMidi VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.13
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

# Build instructions:
#   cmake -B build -DCMAKE_BUILD_TYPE=Release
#   cmake --build build --config Release
# First configure clones JUCE (~150MB shallow) — needs network access once.

set(FORMATS VST3)
if(APPLE)
    list(APPEND FORMATS AU)
endif()

juce_add_plugin(FormulaMidi
    COMPANY_NAME "Matematica"
    PLUGIN_MANUFACTURER_CODE Mtmt
    PLUGIN_CODE Fmid
    FORMATS ${FORMATS}
    PRODUCT_NAME "Formula midi by Matematica"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
)

target_sources(FormulaMidi PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
    Source/Engine/StyleLibrary.cpp
    Source/Engine/HarmonicContext.cpp
    Source/Engine/ScaleQuantizer.cpp
    Source/Engine/MidiGeneratorEngine.cpp
    Source/Playback/PatternSequencer.cpp
    Source/Playback/PreviewSynthEngine.cpp
    Source/Export/MultitrackMidiExporter.cpp
)

target_compile_definitions(FormulaMidi PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(FormulaMidi PRIVATE
    juce::juce_audio_utils
    juce::juce_audio_processors
    juce::juce_dsp
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
