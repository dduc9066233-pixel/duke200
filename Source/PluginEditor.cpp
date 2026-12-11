#include "PluginEditor.h"

DukeDiziAudioProcessorEditor::DukeDiziAudioProcessorEditor(DukeDiziAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(560, 360);
    title.setText("DUKE DIZI", juce::dontSendNotification);
    title.setFont(juce::Font(juce::FontOptions(32.0f, juce::Font::bold)));
    title.setColour(juce::Label::textColourId, juce::Colour(0xffe8c77a));
    addAndMakeVisible(title);
    subtitle.setText("CHINESE BAMBOO FLUTE  /  VERSION 1.0", juce::dontSendNotification);
    subtitle.setFont(juce::Font(juce::FontOptions(12.0f)));
    subtitle.setColour(juce::Label::textColourId, juce::Colour(0xffb9b5aa));
    addAndMakeVisible(subtitle);

    presetLabel.setText("INSTRUMENT", juce::dontSendNotification);
    addAndMakeVisible(presetLabel);
    for (int i = 0; i < 11; ++i)
        presetBox.addItem(DukeDiziAudioProcessor::presetNames[static_cast<size_t>(i)], i + 1);
    presetBox.setSelectedId(processor.getSelectedPreset() + 1, juce::dontSendNotification);
    presetBox.onChange = [this] { processor.selectPreset(presetBox.getSelectedId() - 1); };
    addAndMakeVisible(presetBox);

    auto setupSlider = [this](juce::Slider& s, juce::Label& l, const juce::String& name)
    {
        l.setText(name, juce::dontSendNotification);
        l.setColour(juce::Label::textColourId, juce::Colour(0xffded8c9));
        addAndMakeVisible(l);
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 72, 22);
        s.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffc69d4c));
        s.setColour(juce::Slider::thumbColourId, juce::Colour(0xffffdf91));
        addAndMakeVisible(s);
    };
    setupSlider(outputSlider, outputLabel, "OUTPUT");
    setupSlider(reverbSlider, reverbLabel, "REVERB");
    setupSlider(chorusSlider, chorusLabel, "CHORUS");
    outputAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.parameters, "output", outputSlider);
    reverbAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.parameters, "reverb", reverbSlider);
    chorusAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.parameters, "chorus", chorusSlider);
}

void DukeDiziAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff11151c));
    g.setColour(juce::Colour(0xff242b35));
    g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(12.0f), 14.0f);
    g.setColour(juce::Colour(0xff9e7a3e));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(12.0f), 14.0f, 1.2f);
    g.setColour(juce::Colour(0xffc69d4c));
    g.drawLine(28.0f, 91.0f, 532.0f, 91.0f, 1.0f);
}

void DukeDiziAudioProcessorEditor::resized()
{
    title.setBounds(28, 20, 300, 42);
    subtitle.setBounds(30, 62, 360, 22);
    presetLabel.setBounds(30, 111, 130, 22);
    presetBox.setBounds(30, 136, 500, 34);
    outputLabel.setBounds(58, 193, 110, 22);
    reverbLabel.setBounds(225, 193, 110, 22);
    chorusLabel.setBounds(392, 193, 110, 22);
    outputSlider.setBounds(38, 210, 150, 130);
    reverbSlider.setBounds(205, 210, 150, 130);
    chorusSlider.setBounds(372, 210, 150, 130);
}
