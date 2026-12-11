cmake_minimum_required(VERSION 3.22)
project(DUKE_DIZI VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/Assets/CWS_DiZi_Free.sf2")
    message(FATAL_ERROR "Missing Assets/CWS_DiZi_Free.sf2. Upload the supplied SoundFont to this exact path before building.")
endif()

include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

FetchContent_Declare(tinysoundfont
    GIT_REPOSITORY https://github.com/schellingb/TinySoundFont.git
    GIT_TAG main
    GIT_SHALLOW TRUE)
FetchContent_GetProperties(tinysoundfont)
if(NOT tinysoundfont_POPULATED)
    FetchContent_Populate(tinysoundfont)
endif()

juce_add_binary_data(DukeDiziAssets SOURCES Assets/CWS_DiZi_Free.sf2)

juce_add_plugin(DUKE_DIZI
    COMPANY_NAME "DUKE DUKE ENTERTAINMENT"
    BUNDLE_ID "com.dukeduke.duke-dizi"
    PLUGIN_MANUFACTURER_CODE DkDk
    PLUGIN_CODE DkD1
    PRODUCT_NAME "DUKE DIZI"
    DESCRIPTION "Chinese Dizi and Xiao sample instrument"
    FORMATS VST3 Standalone
    VST3_CATEGORIES Instrument Synth
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE)

target_sources(DUKE_DIZI PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h)

target_include_directories(DUKE_DIZI PRIVATE ${tinysoundfont_SOURCE_DIR})
target_compile_definitions(DUKE_DIZI PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(DUKE_DIZI PRIVATE
    DukeDiziAssets
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags)

if(MSVC)
    target_compile_options(DUKE_DIZI PRIVATE /utf-8 /W4)
endif()
