#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class SpoolTapeDelayAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit SpoolTapeDelayAudioProcessorEditor(SpoolTapeDelayAudioProcessor&);
    ~SpoolTapeDelayAudioProcessorEditor() override = default;
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    struct Knob : juce::Component
    {
        Knob(const juce::String& labelText, juce::AudioProcessorValueTreeState& state, const juce::String& parameter);
        void paint(juce::Graphics&) override;
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };

    SpoolTapeDelayAudioProcessor& processor;
    Knob time, feedback, mix, tone, wobble, drive;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SpoolTapeDelayAudioProcessorEditor)
};
