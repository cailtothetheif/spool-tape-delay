#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

namespace
{
    constexpr float pi = 3.14159265358979323846f;
    float softClip(float x, float amount)
    {
        const float drive = 1.0f + amount * 9.0f;
        return std::tanh(x * drive) / std::tanh(drive);
    }
}

SpoolTapeDelayAudioProcessor::SpoolTapeDelayAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout SpoolTapeDelayAudioProcessor::createParameterLayout()
{
    using P = juce::AudioParameterFloat;
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add(std::make_unique<P>("time", "Time", juce::NormalisableRange<float>(50.0f, 1200.0f, 1.0f), 360.0f, " ms"));
    layout.add(std::make_unique<P>("feedback", "Feedback", juce::NormalisableRange<float>(0.0f, 0.92f, 0.001f), 0.38f));
    layout.add(std::make_unique<P>("mix", "Mix", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.28f));
    layout.add(std::make_unique<P>("tone", "Tone", juce::NormalisableRange<float>(800.0f, 12000.0f, 1.0f, 0.35f), 6500.0f, " Hz"));
    layout.add(std::make_unique<P>("wobble", "Wobble", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.18f));
    layout.add(std::make_unique<P>("drive", "Drive", juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f), 0.12f));
    return layout;
}

void SpoolTapeDelayAudioProcessor::prepareToPlay(double sampleRate, int)
{
    currentSampleRate = sampleRate;
    const auto size = static_cast<size_t>(std::ceil(sampleRate * 4.0)) + 8;
    delayL.assign(size, 0.0f);
    delayR.assign(size, 0.0f);
    writePosition = 0;
    lfoPhase = 0.0;
    toneStateL = toneStateR = 0.0f;
}

void SpoolTapeDelayAudioProcessor::releaseResources()
{
    delayL.clear();
    delayR.clear();
}

bool SpoolTapeDelayAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto mainIn = layouts.getMainInputChannelSet();
    const auto mainOut = layouts.getMainOutputChannelSet();
    return (mainIn == juce::AudioChannelSet::mono() || mainIn == juce::AudioChannelSet::stereo())
        && mainIn == mainOut;
}

void SpoolTapeDelayAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = buffer.getNumChannels();
    const int samples = buffer.getNumSamples();
    if (delayL.empty() || delayR.empty())
        return;

    const float timeMs = parameters.getRawParameterValue("time")->load();
    const float feedback = parameters.getRawParameterValue("feedback")->load();
    const float mix = parameters.getRawParameterValue("mix")->load();
    const float tone = parameters.getRawParameterValue("tone")->load();
    const float wobble = parameters.getRawParameterValue("wobble")->load();
    const float drive = parameters.getRawParameterValue("drive")->load();

    const float toneCoeff = 1.0f - std::exp(-2.0f * pi * tone / static_cast<float>(currentSampleRate));
    const int capacity = static_cast<int>(delayL.size());

    for (int i = 0; i < samples; ++i)
    {
        const float wow = std::sin(static_cast<float>(lfoPhase)) * wobble * 0.0035f;
        const float flutter = std::sin(static_cast<float>(lfoPhase * 7.13)) * wobble * 0.0007f;
        const float delayMs = juce::jlimit(20.0f, 3900.0f, timeMs * (1.0f + wow + flutter));
        const float delaySamples = juce::jlimit(1.0f, static_cast<float>(capacity - 2),
            delayMs * 0.001f * static_cast<float>(currentSampleRate));
        const int readPosition = (writePosition - static_cast<int>(delaySamples) + capacity) % capacity;
        const int readNext = (readPosition + 1) % capacity;
        const float fraction = delaySamples - std::floor(delaySamples);

        const float inL = buffer.getReadPointer(0)[i];
        const float inR = channels > 1 ? buffer.getReadPointer(1)[i] : inL;

        const float delayedL = delayL[static_cast<size_t>(readPosition)] * (1.0f - fraction)
                             + delayL[static_cast<size_t>(readNext)] * fraction;
        const float delayedR = delayR[static_cast<size_t>(readPosition)] * (1.0f - fraction)
                             + delayR[static_cast<size_t>(readNext)] * fraction;

        toneStateL += toneCoeff * (delayedL - toneStateL);
        toneStateR += toneCoeff * (delayedR - toneStateR);

        const float feedbackL = softClip(toneStateL, drive);
        const float feedbackR = softClip(toneStateR, drive);

        delayL[static_cast<size_t>(writePosition)] = inL + feedbackR * feedback;
        delayR[static_cast<size_t>(writePosition)] = inR + feedbackL * feedback;

        buffer.getWritePointer(0)[i] = inL * (1.0f - mix) + delayedL * mix;
        if (channels > 1)
            buffer.getWritePointer(1)[i] = inR * (1.0f - mix) + delayedR * mix;

        writePosition = (writePosition + 1) % capacity;
        lfoPhase += 2.0 * juce::MathConstants<double>::pi * 0.33 / currentSampleRate;
        if (lfoPhase > 2.0 * juce::MathConstants<double>::pi)
            lfoPhase -= 2.0 * juce::MathConstants<double>::pi;
    }
}

juce::AudioProcessorEditor* SpoolTapeDelayAudioProcessor::createEditor()
{
    return new SpoolTapeDelayAudioProcessorEditor(*this);
}

void SpoolTapeDelayAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void SpoolTapeDelayAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new SpoolTapeDelayAudioProcessor();
}
