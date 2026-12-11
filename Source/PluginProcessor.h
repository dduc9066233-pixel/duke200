#pragma once
#include <JuceHeader.h>
#include <array>
#include <vector>
#include <juce_dsp/juce_dsp.h>

struct tsf;

class DukeDiziAudioProcessor final : public juce::AudioProcessor
{
public:
    DukeDiziAudioProcessor();
    ~DukeDiziAudioProcessor() override;
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 8.0; }
    int getNumPrograms() override { return 11; }
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    juce::AudioProcessorValueTreeState parameters;
    void selectPreset(int index);
    int getSelectedPreset() const;
    static const std::array<const char*, 11> presetNames;

private:
    tsf* soundFont = nullptr;
    juce::dsp::Reverb reverb;
    juce::dsp::Chorus<float> chorus;
    int activePreset = 0;
    std::vector<float> renderBuffer;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    void renderSegment(juce::AudioBuffer<float>& output, int start, int count);
    void handleMidiMessage(const juce::MidiMessage& message);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DukeDiziAudioProcessor)
};
