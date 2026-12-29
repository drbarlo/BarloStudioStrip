#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"
#include <array>
#include <memory>

class Strip69LookAndFeel : public juce::LookAndFeel_V4
{
public:
    static constexpr int kThumbRadius = 15;

    int getSliderThumbRadius (juce::Slider&) override { return kThumbRadius; }

    void drawRotarySlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPosProportional,
                           float rotaryStartAngle,
                           float rotaryEndAngle,
                           juce::Slider& slider) override;

    void drawLinearSlider (juce::Graphics& g,
                           int x, int y, int width, int height,
                           float sliderPos,
                           float minSliderPos,
                           float maxSliderPos,
                           const juce::Slider::SliderStyle style,
                           juce::Slider& slider) override;
};

class BarloStudioStrip69AudioProcessorEditor : public juce::AudioProcessorEditor,
                                               private juce::Timer
{
public:
    explicit BarloStudioStrip69AudioProcessorEditor (BarloStudioStrip69AudioProcessor&);
    ~BarloStudioStrip69AudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void configureConsoleKnob (juce::Slider& knob, double defaultVal, const juce::String& suffix,
                               juce::Colour capCol, int numDetents = 0);
    void stylePillButton (juce::TextButton& btn, juce::Colour onBg, juce::Colour onText = juce::Colours::white);
    void syncFromParams();
    void resetEqFlat();
    void drawAnalogVuMeter (juce::Graphics& g, juce::Rectangle<float> area);

    BarloStudioStrip69AudioProcessor& audioProcessor;
    Strip69LookAndFeel lnf;

    // Top Utility Bar
    juce::TextButton os2xBtn   { "2x" };
    juce::TextButton os4xBtn   { "4x" };
    juce::TextButton os8xBtn   { "8x" };
    juce::TextButton autoHqBtn { "AUTO 8x MIXDOWN" };
    juce::TextButton phaseBtn  { "PHASE 0" };
    juce::TextButton activeBtn { "ACTIVE" };

    // Bay 1: Preamp & Transformers
    juce::TextButton preInBtn       { "IN" };
    juce::TextButton preV376Btn     { "V376" };
    juce::TextButton preHeliosBtn   { "HELIOS" };
    juce::TextButton pre1073Btn     { "1073" };
    juce::TextButton preAutoGainBtn { "AUTO-GAIN" };
    juce::Slider     preDriveKnob;
    juce::Slider     preTrimKnob;

    // Bay 2: Helios 69 Continuous Inductor EQ
    juce::TextButton eqInBtn     { "IN" };
    juce::TextButton hpfOffBtn   { "OFF" };
    juce::TextButton hpf45Btn    { "45" };
    juce::TextButton hpf80Btn    { "80" };
    juce::TextButton hpf110Btn   { "110" };
    juce::TextButton eqFlatBtn   { "EQ FLAT" };
    juce::Slider     bassGainKnob;
    juce::Slider     midGainKnob;
    juce::Slider     trebGainKnob;
    juce::Slider     bassFreqKnob;
    juce::Slider     midFreqKnob;

    // Bay 3: Dynamics (LA-3A / GREEN VARI-MU) + VU Meter
    juce::TextButton dynInBtn      { "IN" };
    juce::TextButton dynLa3aBtn    { "LA-3A" };
    juce::TextButton dynGreenBtn   { "GREEN VARI-MU" };
    juce::TextButton dynAltBtn     { "COMP" };
    juce::TextButton vuGrBtn       { "VU: GR" };
    juce::TextButton vuOutBtn      { "OUT" };
    juce::TextButton vuInBtn       { "IN" };
    juce::Slider     peakRedKnob;
    juce::Slider     makeupKnob;
    juce::Slider     ctrl3Knob;
    juce::Slider     mixKnob;

    // Bay 4: Master Console Fader
    juce::Slider     outFader;

    // Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> preDriveAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> preTrimAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> bassGainAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> midGainAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> trebGainAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> bassFreqAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> midFreqAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> peakRedAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> makeupAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> ctrl3Attach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mixAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outFaderAttach;

    // Cached UI state
    bool preIn       = true;
    int  preModel    = 1;
    bool preAutoGain = true;
    bool eqIn        = true;
    int  hpfIdx      = 0;
    int  bassFreqIdx = 1;
    int  midFreqIdx  = 2;
    bool dynIn       = true;
    int  dynMode     = 0;
    bool altSwitch   = false;
    bool phaseInv    = false;
    bool isActive    = true;
    int  osMode      = 0;
    bool autoHq      = true;

    int   vuMode          = 0; // 0 = GR, 1 = OUT, 2 = IN (UI-local meter switch)
    float vuNeedleDb      = 0.0f;
    float peakHoldLevel   = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BarloStudioStrip69AudioProcessorEditor)
};
