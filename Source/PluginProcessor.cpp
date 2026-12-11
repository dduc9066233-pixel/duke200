#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <BinaryData.h>

#define TSF_IMPLEMENTATION
#include "tsf.h"

const std::array<const char*, 11> DukeDiziAudioProcessor::presetNames {
    "CWS Tenor 1", "CWS Tenor 2", "CWS Tenor Trill", "CWS Tenor Short",
    "CWS Tenor Trillone", "CWS Bass 1", "CWS Bass Xiao", "CWS Treble 1",
    "CWS Treble 2", "CWS Attack", "CWS Articulation"
};

juce::AudioProcessorValueTreeState::ParameterLayout DukeDiziAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add(std::make_unique<juce::AudioParameterFloat>("output", "Output", juce::NormalisableRange<float>(0.0f, 1.5f, 0.001f), 0.85f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("reverb", "Reverb", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.18f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("chorus", "Chorus", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.12f));
    layout.add(std::make_unique<juce::AudioParameterInt>("preset", "Preset", 0, 10, 0));
    return layout;
}

DukeDiziAudioProcessor::DukeDiziAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "DUKE_DIZI_STATE", createParameterLayout())
{
}

DukeDiziAudioProcessor::~DukeDiziAudioProcessor() { releaseResources(); }

void DukeDiziAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    renderBuffer.resize(8192u * 2u);
    if (soundFont != nullptr) { tsf_close(soundFont); soundFont = nullptr; }

    auto* loaded = tsf_load_memory(BinaryData::CWS_DiZi_Free_sf2,
                                   static_cast<int>(BinaryData::CWS_DiZi_Free_sf2Size));
    if (loaded == nullptr) return;

    soundFont = loaded;
    tsf_set_output(loaded, TSF_STEREO_INTERLEAVED, static_cast<int>(sampleRate), 0.0f);
    tsf_set_max_voices(loaded, 128);
    tsf_set_volume(loaded, 1.0f);
    activePreset = getSelectedPreset();
    for (int ch = 0; ch < 16; ++ch)
        tsf_channel_set_presetindex(loaded, ch, activePreset);

    juce::dsp::ProcessSpec spec { sampleRate, static_cast<juce::uint32>(juce::jmax(1, samplesPerBlock)), 2 };
    reverb.prepare(spec);
    chorus.prepare(spec);
    reverb.reset();
    chorus.reset();
    chorus.setRate(0.22f);
    chorus.setDepth(0.18f);
    chorus.setCentreDelay(7.0f);
    chorus.setFeedback(0.08f);
}

void DukeDiziAudioProcessor::releaseResources()
{
    if (soundFont != nullptr) { tsf_close(soundFont); soundFont = nullptr; }
    reverb.reset();
    chorus.reset();
}

bool DukeDiziAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void DukeDiziAudioProcessor::renderSegment(juce::AudioBuffer<float>& output, int start, int count)
{
    if (count <= 0 || soundFont == nullptr) return;
    auto* left = output.getWritePointer(0, start);
    auto* right = output.getWritePointer(1, start);
    int rendered = 0;
    while (rendered < count)
    {
        const int chunk = juce::jmin(8192, count - rendered);
        tsf_render_float(soundFont, renderBuffer.data(), chunk, 0);
        for (int i = 0; i < chunk; ++i)
        {
            left[rendered + i] = renderBuffer[static_cast<size_t>(i) * 2u];
            right[rendered + i] = renderBuffer[static_cast<size_t>(i) * 2u + 1u];
        }
        rendered += chunk;
    }
}

void DukeDiziAudioProcessor::handleMidiMessage(const juce::MidiMessage& m)
{
    if (soundFont == nullptr) return;
    const int ch = juce::jlimit(0, 15, m.getChannel() - 1);
    if (m.isNoteOn())
        tsf_channel_note_on(soundFont, ch, m.getNoteNumber(), m.getFloatVelocity());
    else if (m.isNoteOff())
        tsf_channel_note_off(soundFont, ch, m.getNoteNumber());
    else if (m.isProgramChange())
        tsf_channel_set_presetindex(soundFont, ch, juce::jlimit(0, 10, m.getProgramChangeNumber()));
    else if (m.isPitchWheel())
        tsf_channel_set_pitchwheel(soundFont, ch, m.getPitchWheelValue());
    else if (m.isController())
        tsf_channel_midi_control(soundFont, ch, m.getControllerNumber(), m.getControllerValue());
}

void DukeDiziAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const int numSamples = buffer.getNumSamples();
    buffer.clear();
    if (soundFont == nullptr) return;

    // Read the parameter directly so host automation and saved project state work.
    const int wanted = getSelectedPreset();
    if (wanted != activePreset)
    {
        activePreset = wanted;
        for (int ch = 0; ch < 16; ++ch)
            tsf_channel_set_presetindex(soundFont, ch, activePreset);
    }

    int cursor = 0;
    for (const auto metadata : midi)
    {
        const int eventPos = juce::jlimit(cursor, numSamples, metadata.samplePosition);
        renderSegment(buffer, cursor, eventPos - cursor);
        handleMidiMessage(metadata.getMessage());
        cursor = eventPos;
    }
    renderSegment(buffer, cursor, numSamples - cursor);

    const float rev = parameters.getRawParameterValue("reverb")->load();
    const float cho = parameters.getRawParameterValue("chorus")->load();
    juce::dsp::Reverb::Parameters rp;
    rp.roomSize = 0.45f; rp.damping = 0.55f;
    rp.wetLevel = rev * 0.45f; rp.dryLevel = 1.0f - rev * 0.18f;
    rp.width = 1.0f; rp.freezeMode = 0.0f;
    reverb.setParameters(rp);
    auto block = juce::dsp::AudioBlock<float>(buffer);
    auto context = juce::dsp::ProcessContextReplacing<float>(block);
    reverb.process(context);
    chorus.setMix(cho * 0.5f);
    chorus.process(context);
    buffer.applyGain(parameters.getRawParameterValue("output")->load());
}

juce::AudioProcessorEditor* DukeDiziAudioProcessor::createEditor() { return new DukeDiziAudioProcessorEditor(*this); }
int DukeDiziAudioProcessor::getCurrentProgram() { return getSelectedPreset(); }
void DukeDiziAudioProcessor::setCurrentProgram(int index) { selectPreset(index); }
const juce::String DukeDiziAudioProcessor::getProgramName(int index)
{
    return index >= 0 && index < 11 ? presetNames[static_cast<size_t>(index)] : juce::String();
}
void DukeDiziAudioProcessor::selectPreset(int index)
{
    index = juce::jlimit(0, 10, index);
    parameters.getParameter("preset")->setValueNotifyingHost(
        parameters.getParameterRange("preset").convertTo0to1(static_cast<float>(index)));
}
int DukeDiziAudioProcessor::getSelectedPreset() const
{
    return juce::jlimit(0, 10, static_cast<int>(parameters.getRawParameterValue("preset")->load()));
}

void DukeDiziAudioProcessor::getStateInformation(juce::MemoryBlock& dest)
{
    if (auto xml = parameters.copyState().createXml()) copyXmlToBinary(*xml, dest);
}
void DukeDiziAudioProcessor::setStateInformation(const void* data, int size)
{
    if (auto xml = getXmlFromBinary(data, size))
        if (xml->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new DukeDiziAudioProcessor(); }
