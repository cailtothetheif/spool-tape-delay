#include "PluginEditor.h"

namespace
{
    const juce::Colour black(0xff050509);
    const juce::Colour panel(0xff111018);
    const juce::Colour panelHi(0xff1b1420);
    const juce::Colour border(0xff65304f);
    const juce::Colour pink(0xffff6fcf);
    const juce::Colour hotPink(0xffffa1df);
    const juce::Colour pale(0xffffe5f5);
    const juce::Colour muted(0xffb36b99);

    // Deliberately blocky five-point star, drawn from square pixels.
    void drawPixelStar(juce::Graphics& g, int x, int y, int s)
    {
        g.fillRect(x + 2*s, y, s, s);
        g.fillRect(x + s, y + s, 3*s, s);
        g.fillRect(x, y + 2*s, 5*s, s);
        g.fillRect(x + s, y + 3*s, 3*s, s);
        g.fillRect(x + 2*s, y + 4*s, s, s);
        g.fillRect(x + 2*s, y + 2*s, s, s);
    }

    juce::Font pixelFont(float size, bool bold = false)
    {
        return juce::Font(juce::Font::getDefaultMonospacedFontName(), size,
                          bold ? juce::Font::bold : juce::Font::plain);
    }
}

SpoolTapeDelayAudioProcessorEditor::Knob::Knob(const juce::String& labelText,
    juce::AudioProcessorValueTreeState& state, const juce::String& parameter)
{
    label.setText(labelText, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setColour(juce::Label::textColourId, hotPink);
    label.setFont(pixelFont(10.0f, true));
    addAndMakeVisible(label);

    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 72, 18);
    slider.setColour(juce::Slider::rotarySliderFillColourId, pink);
    slider.setColour(juce::Slider::rotarySliderOutlineColourId, border);
    slider.setColour(juce::Slider::thumbColourId, pale);
    slider.setColour(juce::Slider::textBoxTextColourId, pale);
    slider.setColour(juce::Slider::textBoxBackgroundColourId, black);
    slider.setColour(juce::Slider::textBoxOutlineColourId, border);
    slider.setLookAndFeel(nullptr);
    addAndMakeVisible(slider);
    attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(state, parameter, slider);
}

void SpoolTapeDelayAudioProcessorEditor::Knob::paint(juce::Graphics& g)
{
    auto r = getLocalBounds();
    g.setColour(panel);
    g.fillRect(r);
    g.setColour(border);
    g.drawRect(r, 1);
    g.setColour(juce::Colour(0xff291326));
    g.fillRect(4, 4, r.getWidth() - 8, 2);
}

SpoolTapeDelayAudioProcessorEditor::SpoolTapeDelayAudioProcessorEditor(SpoolTapeDelayAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p),
      time("TIME", p.parameters, "time"),
      feedback("FEEDBACK", p.parameters, "feedback"),
      mix("MIX", p.parameters, "mix"),
      tone("TONE", p.parameters, "tone"),
      wobble("WOBBLE", p.parameters, "wobble"),
      drive("DRIVE", p.parameters, "drive")
{
    for (auto* k : { &time, &feedback, &mix, &tone, &wobble, &drive })
        addAndMakeVisible(*k);
    setSize(560, 350);
}

void SpoolTapeDelayAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(black);

    // Pixel-grid border and retro device header.
    g.setColour(pink);
    g.fillRect(0, 0, getWidth(), 4);
    g.fillRect(0, 4, 4, getHeight() - 4);
    g.fillRect(getWidth() - 4, 4, 4, getHeight() - 4);
    g.fillRect(0, getHeight() - 4, getWidth(), 4);

    drawPixelStar(g, 22, 23, 4);
    drawPixelStar(g, 510, 24, 3);
    drawPixelStar(g, 493, 56, 2);
    drawPixelStar(g, 34, 305, 2);

    g.setColour(pale);
    g.setFont(pixelFont(27.0f, true));
    g.drawText("SPOOL", 54, 15, 210, 35, juce::Justification::centredLeft);

    g.setColour(pink);
    g.setFont(pixelFont(10.0f, true));
    g.drawText("T A P E   D E L A Y   //   V. 0 1", 56, 51, 280, 17,
               juce::Justification::centredLeft);

    g.setColour(muted);
    g.setFont(pixelFont(9.0f));
    g.drawText("DIGITAL ECHO UNIT", 330, 27, 190, 16, juce::Justification::centredRight);
    g.drawText("[ STEREO ]  [ 44.1 KHZ + ]", 330, 45, 190, 16, juce::Justification::centredRight);

    g.setColour(border);
    g.fillRect(20, 78, 520, 2);
    g.setColour(panelHi);
    g.fillRect(20, 84, 520, 22);
    g.setColour(hotPink);
    g.setFont(pixelFont(9.0f, true));
    g.drawText("/// CONTROL DECK ///", 28, 87, 500, 16, juce::Justification::centredLeft);

    g.setColour(muted);
    g.setFont(pixelFont(9.0f));
    g.drawText("LOVELESS AUDIO", 28, 321, 500, 14,
               juce::Justification::centred);
}

void SpoolTapeDelayAudioProcessorEditor::resized()
{
    const int left = 20, top = 116, gap = 7, w = 80, h = 190;
    Knob* knobs[] = { &time, &feedback, &mix, &tone, &wobble, &drive };
    for (int i = 0; i < 6; ++i)
    {
        const int x = left + i * (w + gap);
        knobs[i]->setBounds(x, top, w, h);
        knobs[i]->label.setBounds(2, 8, w - 4, 22);
        knobs[i]->slider.setBounds(2, 31, w - 4, 151);
    }
}
