#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class DukeDiziAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit DukeDiziAudioProcessorEditor(DukeDiziAudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    DukeDiziAudioProcessor& processor;
    juce::ComboBox presetBox;
    juce::Slider outputSlider, reverbSlider, chorusSlider;
    juce::Label title, subtitle, presetLabel, outputLabel, reverbLabel, chorusLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outputAttachment, reverbAttachment, chorusAttachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DukeDiziAudioProcessorEditor)
};
