#include "PluginEditor.h"

void Strip69LookAndFeel::drawRotarySlider (juce::Graphics& g,
                                           int x, int y, int width, int height,
                                           float sliderPosProportional,
                                           float rotaryStartAngle,
                                           float rotaryEndAngle,
                                           juce::Slider& slider)
{
    const bool isDimmed = ! slider.isEnabled();
    const float alpha = isDimmed ? 0.36f : 1.0f;
    const int detents = static_cast<int> (slider.getProperties().getWithDefault ("numDetents", 0));
    const auto capHex = slider.getProperties().getWithDefault ("capColour", juce::String ("ff3a3e45")).toString();
    const juce::Colour capCol = juce::Colour::fromString (capHex);

    const float boundsSize = static_cast<float> (std::min (width, height));
    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float cy = static_cast<float> (y) + static_cast<float> (height) * 0.5f;
    const float radius = boundsSize * 0.34f;
    const float angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

    if (detents > 1)
    {
        // Classic Helios / Marconi Detented Frequency Selector
        const float dotRing = radius + 6.5f;
        for (int i = 0; i < detents; ++i)
        {
            const float frac = static_cast<float> (i) / static_cast<float> (detents - 1);
            const float a = rotaryStartAngle + frac * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
            const float dx = cx + std::cos (a) * dotRing;
            const float dy = cy + std::sin (a) * dotRing;
            const bool active = (std::abs (frac - sliderPosProportional) < (0.45f / static_cast<float> (detents)));
            g.setColour ((active ? juce::Colour (0xffffb84d) : juce::Colour (0xff7d838e)).withAlpha (alpha));
            g.fillEllipse (dx - (active ? 2.8f : 1.7f), dy - (active ? 2.8f : 1.7f),
                           active ? 5.6f : 3.4f, active ? 5.6f : 3.4f);
        }

        g.setColour (juce::Colours::black.withAlpha (0.45f * alpha));
        g.fillEllipse (cx - radius + 1.5f, cy - radius + 2.5f, radius * 2.0f, radius * 2.0f);

        juce::ColourGradient baseGrad (capCol.brighter (0.28f).withAlpha (alpha), cx - radius * 0.4f, cy - radius * 0.5f,
                                       capCol.darker (0.55f).withAlpha (alpha), cx + radius * 0.5f, cy + radius * 0.6f, false);
        g.setGradientFill (baseGrad);
        g.fillEllipse (cx - radius * 0.88f, cy - radius * 0.88f, radius * 1.76f, radius * 1.76f);

        // Cream console pointer bar
        const float ptrAngle = angle - juce::MathConstants<float>::halfPi;
        juce::Path bar;
        bar.startNewSubPath (cx + std::cos (ptrAngle) * (radius * 1.02f),
                             cy + std::sin (ptrAngle) * (radius * 1.02f));
        bar.lineTo (cx + std::cos (ptrAngle + 2.30f) * (radius * 0.55f),
                    cy + std::sin (ptrAngle + 2.30f) * (radius * 0.55f));
        bar.lineTo (cx + std::cos (ptrAngle + juce::MathConstants<float>::pi) * (radius * 0.72f),
                    cy + std::sin (ptrAngle + juce::MathConstants<float>::pi) * (radius * 0.72f));
        bar.lineTo (cx + std::cos (ptrAngle - 2.30f) * (radius * 0.55f),
                    cy + std::sin (ptrAngle - 2.30f) * (radius * 0.55f));
        bar.closeSubPath();

        g.setColour (juce::Colour (0xfff4ecd8).withAlpha (alpha));
        g.fillPath (bar);
        g.setColour (juce::Colour (0xff23252a).withAlpha (alpha));
        g.strokePath (bar, juce::PathStrokeType (1.1f));
        g.setColour (juce::Colour (0xffb52828).withAlpha (alpha));
        g.drawLine (cx, cy, cx + std::cos (ptrAngle) * (radius * 0.92f),
                    cy + std::sin (ptrAngle) * (radius * 0.92f), 2.1f);
        return;
    }

    // Classic European Broadcast / Neve / Helios Console Knob
    const int numTicks = 10;
    const float tickInner = radius + 4.0f;
    const float tickOuter = radius + 7.5f;
    for (int i = 0; i <= numTicks; ++i)
    {
        const float frac = static_cast<float> (i) / static_cast<float> (numTicks);
        const float a = rotaryStartAngle + frac * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
        const bool major = (i == 0 || i == numTicks || i == numTicks / 2);
        g.setColour ((major ? juce::Colour (0xffd8dde5) : juce::Colour (0xff676e7a)).withAlpha (alpha));
        g.drawLine (cx + std::cos (a) * tickInner,
                    cy + std::sin (a) * tickInner,
                    cx + std::cos (a) * (major ? tickOuter + 1.6f : tickOuter),
                    cy + std::sin (a) * (major ? tickOuter + 1.6f : tickOuter),
                    major ? 1.5f : 0.95f);
    }

    g.setColour (juce::Colours::black.withAlpha (0.50f * alpha));
    g.fillEllipse (cx - radius + 1.8f, cy - radius + 3.0f, radius * 2.0f, radius * 2.0f);

    juce::ColourGradient skirtGrad (juce::Colour (0xff3c4048).withAlpha (alpha), cx - radius * 0.4f, cy - radius * 0.6f,
                                    juce::Colour (0xff121418).withAlpha (alpha), cx + radius * 0.5f, cy + radius * 0.7f, false);
    g.setGradientFill (skirtGrad);
    g.fillEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
    g.setColour (juce::Colour (0xff5b616c).withAlpha (alpha));
    g.drawEllipse (cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.0f);

    // Colored Console Cap (Neve Blue / Helios Red / Studio Silver / Green)
    const float capR = radius * 0.66f;
    juce::ColourGradient capGrad (capCol.brighter (0.35f).withAlpha (alpha), cx - capR * 0.45f, cy - capR * 0.55f,
                                  capCol.darker (0.40f).withAlpha (alpha), cx + capR * 0.55f, cy + capR * 0.65f, false);
    g.setGradientFill (capGrad);
    g.fillEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f);
    g.setColour (capCol.darker (0.65f).withAlpha (alpha));
    g.drawEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f, 0.9f);

    // High-contrast ivory pointer line
    const float ptrAngle = angle - juce::MathConstants<float>::halfPi;
    const float cosA = std::cos (ptrAngle);
    const float sinA = std::sin (ptrAngle);
    g.setColour (juce::Colour (0xfff9f6ec).withAlpha (alpha));
    g.drawLine (cx + cosA * (capR * 0.12f), cy + sinA * (capR * 0.12f),
                cx + cosA * (radius * 0.94f), cy + sinA * (radius * 0.94f), 2.4f);
}

void Strip69LookAndFeel::drawLinearSlider (juce::Graphics& g,
                                           int x, int y, int width, int height,
                                           float sliderPos,
                                           float minSliderPos,
                                           float maxSliderPos,
                                           const juce::Slider::SliderStyle style,
                                           juce::Slider& slider)
{
    juce::ignoreUnused (minSliderPos, maxSliderPos, style);

    const bool isDimmed = ! slider.isEnabled();
    const float alpha = isDimmed ? 0.35f : 1.0f;

    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float trackTop = static_cast<float> (y) - 2.0f;
    const float trackBottom = static_cast<float> (y + height) + 2.0f;

    // Console fader recessed slot
    g.setColour (juce::Colour (0xff090b0e).withAlpha (alpha));
    g.fillRoundedRectangle (cx - 3.5f, trackTop, 7.0f, trackBottom - trackTop, 3.0f);
    g.setColour (juce::Colour (0xff31363f).withAlpha (alpha));
    g.drawRoundedRectangle (cx - 3.5f, trackTop, 7.0f, trackBottom - trackTop, 3.0f, 1.0f);

    // Console dB tick marks (+12, +6, 0, -6, -12, -18) -> 0 dB is at 60% from bottom (40% from top)
    const float zeroY = static_cast<float> (y) + static_cast<float> (height) * 0.40f;
    g.setColour (juce::Colour (0xffffc65c).withAlpha (alpha));
    g.drawLine (cx - 20.0f, zeroY, cx - 6.0f, zeroY, 1.6f);
    g.drawLine (cx + 6.0f,  zeroY, cx + 20.0f, zeroY, 1.6f);

    for (float frac : { 0.0f, 0.2f, 0.6f, 0.8f, 1.0f })
    {
        const float ty = static_cast<float> (y) + static_cast<float> (height) * frac;
        g.setColour (juce::Colour (0xff676e7a).withAlpha (alpha));
        g.drawLine (cx - 14.0f, ty, cx - 6.0f, ty, 1.0f);
        g.drawLine (cx + 6.0f,  ty, cx + 14.0f, ty, 1.0f);
    }

    // Classic Sculpted Silver/Black Console Fader Cap
    const float capW = 30.0f;
    const float capH = 28.0f;
    const float capX = cx - capW * 0.5f;
    const float capY = sliderPos - capH * 0.5f;

    g.setColour (juce::Colours::black.withAlpha (0.58f * alpha));
    g.fillRoundedRectangle (capX + 2.0f, capY + 3.0f, capW, capH, 3.0f);

    juce::ColourGradient capGrad (juce::Colour (0xffd5dae2).withAlpha (alpha), capX, capY,
                                  juce::Colour (0xff6d7480).withAlpha (alpha), capX, capY + capH, false);
    g.setGradientFill (capGrad);
    g.fillRoundedRectangle (capX, capY, capW, capH, 3.0f);

    // Concave finger groove
    g.setColour (juce::Colour (0xff23272e).withAlpha (alpha));
    g.fillRect (capX + 2.0f, sliderPos - 3.5f, capW - 4.0f, 7.0f);
    g.setColour (juce::Colour (0xffb52828).withAlpha (alpha));
    g.fillRect (capX + 2.0f, sliderPos - 1.0f, capW - 4.0f, 2.0f);

    g.setColour (juce::Colour (0xfff0f3f7).withAlpha (0.75f * alpha));
    g.drawRoundedRectangle (capX, capY, capW, capH, 3.0f, 1.0f);
}

BarloStudioStrip69AudioProcessorEditor::BarloStudioStrip69AudioProcessorEditor (BarloStudioStrip69AudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&lnf);
    setSize (960, 506);

    auto& apvts = audioProcessor.getAPVTS();

    const juce::Colour redCap    (0xff9c2424);
    const juce::Colour blueCap   (0xff1e5684);
    const juce::Colour amberCap  (0xffb5741c);
    const juce::Colour greenCap  (0xff266e46);
    const juce::Colour silverCap (0xff626974);
    const juce::Colour darkCap   (0xff2f343c);

    // Configure Knobs
    configureConsoleKnob (preDriveKnob,  4.0,   " dB", redCap);
    configureConsoleKnob (preTrimKnob,   0.0,   " dB", silverCap);

    configureConsoleKnob (bassGainKnob,  0.0,   " dB", blueCap);
    configureConsoleKnob (midGainKnob,   0.0,   " dB", amberCap);
    configureConsoleKnob (trebGainKnob,  0.0,   " dB", redCap);
    configureConsoleKnob (bassFreqKnob,  1.0,   "",    darkCap, 4);
    configureConsoleKnob (midFreqKnob,   2.0,   "",    darkCap, 7);

    configureConsoleKnob (peakRedKnob,   3.0,   "",    amberCap);
    configureConsoleKnob (makeupKnob,    0.0,   " dB", silverCap);
    configureConsoleKnob (ctrl3Knob,     2.5,   "",    greenCap);
    configureConsoleKnob (mixKnob,       100.0, " %",  blueCap);

    for (auto* k : { &preDriveKnob, &preTrimKnob,
                     &bassGainKnob, &midGainKnob, &trebGainKnob, &bassFreqKnob, &midFreqKnob,
                     &peakRedKnob, &makeupKnob, &ctrl3Knob, &mixKnob })
        addAndMakeVisible (*k);

    // Master Console Fader
    outFader.setSliderStyle (juce::Slider::LinearVertical);
    outFader.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    outFader.setDoubleClickReturnValue (true, 0.0);
    outFader.setPopupDisplayEnabled (true, true, this);
    outFader.setTextValueSuffix (" dB");
    outFader.setVelocityBasedMode (false);
    addAndMakeVisible (outFader);

    // Attachments
    preDriveAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "preDrive", preDriveKnob);
    preTrimAttach  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "preTrim",  preTrimKnob);
    bassGainAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "bassDb",   bassGainKnob);
    midGainAttach  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "midDb",    midGainKnob);
    trebGainAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "trebDb",   trebGainKnob);
    bassFreqAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "bassFreq", bassFreqKnob);
    midFreqAttach  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "midFreq",  midFreqKnob);
    peakRedAttach  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "peakRed",  peakRedKnob);
    makeupAttach   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "makeupDb", makeupKnob);
    ctrl3Attach    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "ctrl3",    ctrl3Knob);
    mixAttach      = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "dynMix",   mixKnob);
    outFaderAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (apvts, "outDb",    outFader);

    const juce::Colour amberOn   (0xffb57414);
    const juce::Colour greenOn   (0xff237a45);
    const juce::Colour blueOn    (0xff1b5e91);
    const juce::Colour redOn     (0xffa62626);
    const juce::Colour neutralOn (0xff4f5561);

    // Top Bar Buttons
    stylePillButton (os2xBtn,   amberOn);
    stylePillButton (os4xBtn,   amberOn);
    stylePillButton (os8xBtn,   amberOn);
    stylePillButton (autoHqBtn, greenOn);
    stylePillButton (phaseBtn,  amberOn);
    stylePillButton (activeBtn, redOn);

    auto setChoice = [this] (const char* id, int idx)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter (id))
            param->setValueNotifyingHost (param->convertTo0to1 (static_cast<float> (idx)));
        syncFromParams();
    };
    auto toggleBool = [this] (const char* id)
    {
        if (auto* param = audioProcessor.getAPVTS().getParameter (id))
        {
            const bool next = ! (audioProcessor.getAPVTS().getRawParameterValue (id)->load() > 0.5f);
            param->setValueNotifyingHost (next ? 1.0f : 0.0f);
        }
        syncFromParams();
    };

    os2xBtn.onClick   = [setChoice]()  { setChoice ("osMode", 0); };
    os4xBtn.onClick   = [setChoice]()  { setChoice ("osMode", 1); };
    os8xBtn.onClick   = [setChoice]()  { setChoice ("osMode", 2); };
    autoHqBtn.onClick = [toggleBool]() { toggleBool ("autoHqRender"); };
    phaseBtn.onClick  = [toggleBool]() { toggleBool ("phaseInv"); };
    activeBtn.onClick = [toggleBool]() { toggleBool ("active"); };

    // Bay 1: Preamp Buttons
    stylePillButton (preInBtn,       greenOn);
    stylePillButton (preV376Btn,     blueOn);
    stylePillButton (preHeliosBtn,   amberOn);
    stylePillButton (pre1073Btn,     redOn);
    stylePillButton (preAutoGainBtn, greenOn);

    preInBtn.onClick       = [toggleBool]() { toggleBool ("preIn"); };
    preV376Btn.onClick     = [setChoice]()  { setChoice ("preModel", 0); };
    preHeliosBtn.onClick   = [setChoice]()  { setChoice ("preModel", 1); };
    pre1073Btn.onClick     = [setChoice]()  { setChoice ("preModel", 2); };
    preAutoGainBtn.onClick = [toggleBool]() { toggleBool ("preAutoGain"); };

    // Bay 2: EQ Buttons
    stylePillButton (eqInBtn,   greenOn);
    stylePillButton (hpfOffBtn, neutralOn);
    stylePillButton (hpf45Btn,  amberOn);
    stylePillButton (hpf80Btn,  amberOn);
    stylePillButton (hpf110Btn, amberOn);
    stylePillButton (eqFlatBtn, neutralOn);

    eqInBtn.onClick   = [toggleBool]() { toggleBool ("eqIn"); };
    hpfOffBtn.onClick = [setChoice]()  { setChoice ("hpfIdx", 0); };
    hpf45Btn.onClick  = [setChoice]()  { setChoice ("hpfIdx", 1); };
    hpf80Btn.onClick  = [setChoice]()  { setChoice ("hpfIdx", 2); };
    hpf110Btn.onClick = [setChoice]()  { setChoice ("hpfIdx", 3); };
    eqFlatBtn.onClick = [this]()       { resetEqFlat(); };

    // Bay 3: Dynamics & VU Buttons
    stylePillButton (dynInBtn,    greenOn);
    stylePillButton (dynLa3aBtn,  blueOn);
    stylePillButton (dynGreenBtn, greenOn);
    stylePillButton (dynAltBtn,   redOn);
    stylePillButton (vuGrBtn,     amberOn);
    stylePillButton (vuOutBtn,    blueOn);
    stylePillButton (vuInBtn,     greenOn);

    dynInBtn.onClick    = [toggleBool]() { toggleBool ("dynIn"); };
    dynLa3aBtn.onClick  = [setChoice]()  { setChoice ("dynMode", 0); };
    dynGreenBtn.onClick = [setChoice]()  { setChoice ("dynMode", 1); };
    dynAltBtn.onClick   = [toggleBool]() { toggleBool ("altSwitch"); };

    vuGrBtn.onClick  = [this]() { vuMode = 0; syncFromParams(); };
    vuOutBtn.onClick = [this]() { vuMode = 1; syncFromParams(); };
    vuInBtn.onClick  = [this]() { vuMode = 2; syncFromParams(); };

    for (auto* b : { &os2xBtn, &os4xBtn, &os8xBtn, &autoHqBtn, &phaseBtn, &activeBtn,
                     &preInBtn, &preV376Btn, &preHeliosBtn, &pre1073Btn, &preAutoGainBtn,
                     &eqInBtn, &hpfOffBtn, &hpf45Btn, &hpf80Btn, &hpf110Btn, &eqFlatBtn,
                     &dynInBtn, &dynLa3aBtn, &dynGreenBtn, &dynAltBtn,
                     &vuGrBtn, &vuOutBtn, &vuInBtn })
        addAndMakeVisible (*b);

    syncFromParams();
    startTimerHz (30);
}

BarloStudioStrip69AudioProcessorEditor::~BarloStudioStrip69AudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void BarloStudioStrip69AudioProcessorEditor::configureConsoleKnob (juce::Slider& knob, double defaultVal,
                                                                   const juce::String& suffix,
                                                                   juce::Colour capCol, int numDetents)
{
    knob.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    knob.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    knob.setDoubleClickReturnValue (true, defaultVal);
    knob.setPopupDisplayEnabled (true, true, this);
    if (suffix.isNotEmpty())
        knob.setTextValueSuffix (suffix);
    knob.getProperties().set ("capColour", capCol.toString());
    if (numDetents > 1)
        knob.getProperties().set ("numDetents", numDetents);
    knob.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f,
                              juce::MathConstants<float>::pi * 2.75f,
                              true);
}

void BarloStudioStrip69AudioProcessorEditor::stylePillButton (juce::TextButton& btn, juce::Colour onBg, juce::Colour onText)
{
    btn.setClickingTogglesState (false);
    btn.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff22252b));
    btn.setColour (juce::TextButton::buttonOnColourId, onBg);
    btn.setColour (juce::TextButton::textColourOffId, juce::Colour (0xffb7bec9));
    btn.setColour (juce::TextButton::textColourOnId, onText);
}

void BarloStudioStrip69AudioProcessorEditor::resetEqFlat()
{
    auto& apvts = audioProcessor.getAPVTS();
    for (const char* id : { "bassDb", "midDb", "trebDb" })
        if (auto* p = apvts.getParameter (id))
            p->setValueNotifyingHost (p->convertTo0to1 (0.0f));
    if (auto* p = apvts.getParameter ("hpfIdx"))
        p->setValueNotifyingHost (p->convertTo0to1 (0.0f));
    syncFromParams();
}

void BarloStudioStrip69AudioProcessorEditor::syncFromParams()
{
    auto& apvts = audioProcessor.getAPVTS();

    preIn       = (apvts.getRawParameterValue ("preIn")->load() > 0.5f);
    preModel    = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("preModel")->load())));
    preAutoGain = (apvts.getRawParameterValue ("preAutoGain")->load() > 0.5f);
    eqIn        = (apvts.getRawParameterValue ("eqIn")->load() > 0.5f);
    hpfIdx      = juce::jlimit (0, 3, static_cast<int> (std::round (apvts.getRawParameterValue ("hpfIdx")->load())));
    bassFreqIdx = juce::jlimit (0, 3, static_cast<int> (std::round (apvts.getRawParameterValue ("bassFreq")->load())));
    midFreqIdx  = juce::jlimit (0, 6, static_cast<int> (std::round (apvts.getRawParameterValue ("midFreq")->load())));
    dynIn       = (apvts.getRawParameterValue ("dynIn")->load() > 0.5f);
    dynMode     = juce::jlimit (0, 1, static_cast<int> (std::round (apvts.getRawParameterValue ("dynMode")->load())));
    altSwitch   = (apvts.getRawParameterValue ("altSwitch")->load() > 0.5f);
    phaseInv    = (apvts.getRawParameterValue ("phaseInv")->load() > 0.5f);
    isActive    = (apvts.getRawParameterValue ("active")->load() > 0.5f);
    osMode      = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("osMode")->load())));
    autoHq      = (apvts.getRawParameterValue ("autoHqRender")->load() > 0.5f);

    os2xBtn.setToggleState (osMode == 0, juce::dontSendNotification);
    os4xBtn.setToggleState (osMode == 1, juce::dontSendNotification);
    os8xBtn.setToggleState (osMode == 2, juce::dontSendNotification);
    autoHqBtn.setToggleState (autoHq, juce::dontSendNotification);

    phaseBtn.setToggleState (phaseInv, juce::dontSendNotification);
    phaseBtn.setButtonText  (phaseInv ? "PHASE 180" : "PHASE 0");

    activeBtn.setToggleState (isActive, juce::dontSendNotification);
    activeBtn.setButtonText  (isActive ? "ACTIVE" : "BYPASS");

    preInBtn.setToggleState (preIn, juce::dontSendNotification);
    preInBtn.setButtonText  (preIn ? "IN" : "OUT");
    preV376Btn.setToggleState   (preModel == 0, juce::dontSendNotification);
    preHeliosBtn.setToggleState (preModel == 1, juce::dontSendNotification);
    pre1073Btn.setToggleState   (preModel == 2, juce::dontSendNotification);
    preAutoGainBtn.setToggleState (preAutoGain, juce::dontSendNotification);
    preAutoGainBtn.setButtonText  (preAutoGain ? "AUTO-GAIN: ON" : "AUTO-GAIN: OFF");

    preDriveKnob.setEnabled (preIn);
    preTrimKnob.setEnabled  (preIn);

    eqInBtn.setToggleState (eqIn, juce::dontSendNotification);
    eqInBtn.setButtonText  (eqIn ? "IN" : "OUT");
    hpfOffBtn.setToggleState (hpfIdx == 0, juce::dontSendNotification);
    hpf45Btn.setToggleState  (hpfIdx == 1, juce::dontSendNotification);
    hpf80Btn.setToggleState  (hpfIdx == 2, juce::dontSendNotification);
    hpf110Btn.setToggleState (hpfIdx == 3, juce::dontSendNotification);

    bassGainKnob.setEnabled (eqIn);
    midGainKnob.setEnabled  (eqIn);
    trebGainKnob.setEnabled (eqIn);
    bassFreqKnob.setEnabled (eqIn);
    midFreqKnob.setEnabled  (eqIn);

    dynInBtn.setToggleState (dynIn, juce::dontSendNotification);
    dynInBtn.setButtonText  (dynIn ? "IN" : "OUT");
    dynLa3aBtn.setToggleState  (dynMode == 0, juce::dontSendNotification);
    dynGreenBtn.setToggleState (dynMode == 1, juce::dontSendNotification);
    dynAltBtn.setToggleState   (altSwitch, juce::dontSendNotification);
    if (dynMode == 0)
        dynAltBtn.setButtonText (altSwitch ? "LIMIT" : "COMP");
    else
        dynAltBtn.setButtonText (altSwitch ? "FAST ATK" : "STD ATK");

    peakRedKnob.setEnabled (dynIn);
    makeupKnob.setEnabled  (dynIn);
    ctrl3Knob.setEnabled   (dynIn);
    mixKnob.setEnabled     (dynIn);

    vuGrBtn.setToggleState  (vuMode == 0, juce::dontSendNotification);
    vuOutBtn.setToggleState (vuMode == 1, juce::dontSendNotification);
    vuInBtn.setToggleState  (vuMode == 2, juce::dontSendNotification);

    repaint();
}

void BarloStudioStrip69AudioProcessorEditor::timerCallback()
{
    auto& apvts = audioProcessor.getAPVTS();

    const bool pPreIn = (apvts.getRawParameterValue ("preIn")->load() > 0.5f);
    const int  pPreM  = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("preModel")->load())));
    const bool pAg    = (apvts.getRawParameterValue ("preAutoGain")->load() > 0.5f);
    const bool pEqIn  = (apvts.getRawParameterValue ("eqIn")->load() > 0.5f);
    const int  pHpf   = juce::jlimit (0, 3, static_cast<int> (std::round (apvts.getRawParameterValue ("hpfIdx")->load())));
    const int  pBf    = juce::jlimit (0, 3, static_cast<int> (std::round (apvts.getRawParameterValue ("bassFreq")->load())));
    const int  pMf    = juce::jlimit (0, 6, static_cast<int> (std::round (apvts.getRawParameterValue ("midFreq")->load())));
    const bool pDynIn = (apvts.getRawParameterValue ("dynIn")->load() > 0.5f);
    const int  pDynM  = juce::jlimit (0, 1, static_cast<int> (std::round (apvts.getRawParameterValue ("dynMode")->load())));
    const bool pAlt   = (apvts.getRawParameterValue ("altSwitch")->load() > 0.5f);
    const bool pPh    = (apvts.getRawParameterValue ("phaseInv")->load() > 0.5f);
    const bool pAct   = (apvts.getRawParameterValue ("active")->load() > 0.5f);
    const int  pOs    = juce::jlimit (0, 2, static_cast<int> (std::round (apvts.getRawParameterValue ("osMode")->load())));
    const bool pHq    = (apvts.getRawParameterValue ("autoHqRender")->load() > 0.5f);

    bool needsRepaint = false;
    if (pPreIn != preIn || pPreM != preModel || pAg != preAutoGain || pEqIn != eqIn ||
        pHpf != hpfIdx || pBf != bassFreqIdx || pMf != midFreqIdx || pDynIn != dynIn ||
        pDynM != dynMode || pAlt != altSwitch || pPh != phaseInv || pAct != isActive ||
        pOs != osMode || pHq != autoHq)
    {
        syncFromParams();
        needsRepaint = true;
    }

    // Authentic VU needle ballistics
    float targetDb = 0.0f;
    if (vuMode == 0)
        targetDb = juce::jlimit (-20.0f, 0.0f, audioProcessor.getLiveGrDb());
    else if (vuMode == 1)
        targetDb = juce::jlimit (-20.0f, 3.0f, audioProcessor.getLiveOutVuDb());
    else
        targetDb = juce::jlimit (-20.0f, 3.0f, audioProcessor.getLiveInVuDb());

    const float coeff = (vuMode == 0)
        ? ((targetDb < vuNeedleDb) ? 0.45f : 0.22f)   // Fast GR drop, smooth optical/vari-mu return
        : ((targetDb > vuNeedleDb) ? 0.32f : 0.18f);  // 300ms VU ballistics
    const float nextVu = vuNeedleDb + coeff * (targetDb - vuNeedleDb);

    const float rawPk = audioProcessor.getLiveOutPeak();
    const float nextPk = (rawPk > peakHoldLevel) ? rawPk : (peakHoldLevel * 0.90f);

    if (std::abs (nextVu - vuNeedleDb) > 0.03f || std::abs (nextPk - peakHoldLevel) > 0.005f)
    {
        vuNeedleDb    = nextVu;
        peakHoldLevel = nextPk;
        needsRepaint  = true;
    }

    if (needsRepaint)
        repaint();
}

void BarloStudioStrip69AudioProcessorEditor::drawAnalogVuMeter (juce::Graphics& g, juce::Rectangle<float> area)
{
    // Recessed dark bezel
    g.setColour (juce::Colour (0xff0c0e11));
    g.fillRoundedRectangle (area, 6.0f);
    g.setColour (juce::Colour (0xff4e545f));
    g.drawRoundedRectangle (area, 6.0f, 1.4f);

    // Warm Vintage Backlit Parchment Dial Face
    const auto face = area.reduced (5.0f);
    juce::ColourGradient dialGrad (juce::Colour (0xfffff2cf), face.getCentreX(), face.getY(),
                                   juce::Colour (0xffd9b974), face.getCentreX(), face.getBottom(), false);
    g.setGradientFill (dialGrad);
    g.fillRoundedRectangle (face, 4.0f);

    // Pivot point below bottom edge for realistic wide VU arc
    const float px = face.getCentreX();
    const float py = face.getBottom() + 46.0f;
    const float arcR = 114.0f;

    // Angle mapping: -20 dB -> -0.72 rad, 0 dB -> +0.44 rad, +3 dB -> +0.72 rad
    auto dbToAngle = [] (float db) -> float
    {
        const float clamped = juce::jlimit (-20.0f, 3.0f, db);
        if (clamped <= 0.0f)
        {
            const float norm = (clamped + 20.0f) / 20.0f; // 0..1
            const float curved = std::pow (norm, 1.25f);  // Expanded near 0 dB like a real VU meter!
            return -0.72f + curved * (0.44f - (-0.72f));
        }
        const float normPos = clamped / 3.0f;
        return 0.44f + normPos * (0.72f - 0.44f);
    };

    // Draw Black (-20..0) & Red (0..+3) Scale Arc
    {
        juce::Path blackArc;
        blackArc.addCentredArc (px, py, arcR, arcR, 0.0f, dbToAngle (-20.0f), dbToAngle (0.0f), true);
        g.setColour (juce::Colour (0xff1a1712));
        g.strokePath (blackArc, juce::PathStrokeType (1.8f));

        juce::Path redArc;
        redArc.addCentredArc (px, py, arcR, arcR, 0.0f, dbToAngle (0.0f), dbToAngle (3.0f), true);
        g.setColour (juce::Colour (0xffb51c1c));
        g.strokePath (redArc, juce::PathStrokeType (3.2f));
    }

    // Scale Ticks & Labels
    g.setFont (juce::Font (juce::FontOptions (9.2f, juce::Font::bold)));
    const std::array<float, 9> marks = { -20.0f, -10.0f, -7.0f, -5.0f, -3.0f, -1.0f, 0.0f, 2.0f, 3.0f };
    for (float m : marks)
    {
        const float a = dbToAngle (m) - juce::MathConstants<float>::halfPi;
        const bool isRed = (m > 0.0f);
        g.setColour (isRed ? juce::Colour (0xffb51c1c) : juce::Colour (0xff1f1b15));
        g.drawLine (px + std::cos (a) * (arcR - 5.0f), py + std::sin (a) * (arcR - 5.0f),
                    px + std::cos (a) * (arcR + 4.0f), py + std::sin (a) * (arcR + 4.0f), 1.4f);

        const float lx = px + std::cos (a) * (arcR + 13.0f);
        const float ly = py + std::sin (a) * (arcR + 13.0f);
        const juce::String lbl = (m > 0.0f ? "+" : "") + juce::String (static_cast<int> (m));
        g.drawText (lbl, static_cast<int> (lx) - 14, static_cast<int> (ly) - 6, 28, 12, juce::Justification::centred);
    }

    // Dial center title
    g.setColour (juce::Colour (0xff3d3424));
    g.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));
    const juce::String vuTitle = (vuMode == 0) ? "GR (dB)" : ((vuMode == 1) ? "OUT VU" : "IN VU");
    g.drawText (vuTitle, juce::Rectangle<float> (face.getX(), face.getBottom() - 34.0f, face.getWidth(), 16.0f), juce::Justification::centred);

    // Live numeric readout in corner
    g.setFont (juce::Font (juce::FontOptions (9.5f, juce::Font::bold)));
    const juce::String numTxt = juce::String (vuNeedleDb, 1) + " dB";
    g.drawText (numTxt, juce::Rectangle<float> (face.getX() + 6.0f, face.getBottom() - 18.0f, 64.0f, 14.0f), juce::Justification::centredLeft);

    // Clipped Needle Drawing inside face
    {
        juce::Graphics::ScopedSaveState state (g);
        g.reduceClipRegion (face.toNearestInt());

        const float na = dbToAngle (vuNeedleDb) - juce::MathConstants<float>::halfPi;
        const float tipX = px + std::cos (na) * (arcR + 5.0f);
        const float tipY = py + std::sin (na) * (arcR + 5.0f);

        g.setColour (juce::Colours::black.withAlpha (0.24f));
        g.drawLine (px + 2.0f, py + 2.0f, tipX + 2.0f, tipY + 2.0f, 2.2f);

        g.setColour (juce::Colour (0xff141210));
        g.drawLine (px, py, tipX, tipY, 1.8f);

        // Pivot dome
        g.setColour (juce::Colour (0xff1c1e22));
        g.fillEllipse (px - 14.0f, face.getBottom() - 10.0f, 28.0f, 20.0f);
    }

    // Subtle glass reflection highlight
    juce::ColourGradient glass (juce::Colours::white.withAlpha (0.22f), face.getX(), face.getY(),
                                juce::Colours::white.withAlpha (0.0f), face.getX(), face.getY() + 26.0f, false);
    g.setGradientFill (glass);
    g.fillRoundedRectangle (face.withHeight (28.0f), 4.0f);
}

void BarloStudioStrip69AudioProcessorEditor::paint (juce::Graphics& g)
{
    const float w = static_cast<float> (getWidth());
    const float h = static_cast<float> (getHeight());
    auto& apvts = audioProcessor.getAPVTS();

    // 1. Dark Anodized European Studio Console Chassis
    juce::ColourGradient bgGrad (juce::Colour (0xff23272e), 0.0f, 0.0f,
                                 juce::Colour (0xff111317), 0.0f, h, false);
    g.setGradientFill (bgGrad);
    g.fillAll();

    g.setColour (juce::Colour (0xff07080a));
    g.drawRoundedRectangle (4.0f, 4.0f, w - 8.0f, h - 8.0f, 10.0f, 3.0f);
    g.setColour (juce::Colour (0xff565e6b).withAlpha (0.65f));
    g.drawRoundedRectangle (7.0f, 7.0f, w - 14.0f, h - 14.0f, 8.0f, 1.2f);

    // 2. Top Utility Header Bar
    const auto topBar = juce::Rectangle<float> (16.0f, 14.0f, w - 32.0f, 40.0f);
    g.setColour (juce::Colour (0xff15181d));
    g.fillRoundedRectangle (topBar, 7.0f);
    g.setColour (juce::Colour (0xffb0853c));
    g.drawRoundedRectangle (topBar, 7.0f, 1.2f);

    g.setColour (juce::Colour (0xfff7e3b2));
    g.setFont (juce::Font (juce::FontOptions (16.5f, juce::Font::bold)));
    g.drawText ("DR. BARLO  STUDIO STRIP 69  v1.1", 28, 14, 340, 40, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xff9aa2af));
    g.setFont (juce::Font (juce::FontOptions (10.2f, juce::Font::bold)));
    g.drawText ("PRE -> HELIOS 69 EQ -> DYN", 300, 14, 210, 40, juce::Justification::centred);
    g.drawText ("OS:", 504, 14, 28, 40, juce::Justification::centredRight);

    // Helper to draw a console bay frame with colored strip header
    auto drawBay = [&] (juce::Rectangle<float> r, const juce::String& title, juce::Colour accent, bool enabled)
    {
        g.setColour (juce::Colour (0xff191c22));
        g.fillRoundedRectangle (r, 7.0f);
        g.setColour (enabled ? accent.withAlpha (0.70f) : juce::Colour (0xff3c414a));
        g.drawRoundedRectangle (r, 7.0f, 1.4f);

        auto hdr = r.withHeight (32.0f);
        g.setColour (accent.withAlpha (enabled ? 0.22f : 0.08f));
        g.fillRoundedRectangle (hdr, 7.0f);
        g.setColour (juce::Colour (0xff2e333c));
        g.drawHorizontalLine (static_cast<int> (hdr.getBottom()), r.getX() + 4.0f, r.getRight() - 4.0f);

        g.setColour (enabled ? juce::Colour (0xfff3f0e6) : juce::Colour (0xff787e88));
        g.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));
        g.drawText (title, static_cast<int> (r.getX()) + 10, static_cast<int> (r.getY()),
                    static_cast<int> (r.getWidth()) - 56, 32, juce::Justification::centredLeft);
    };

    // 4 Console Bays
    const auto bayPre = juce::Rectangle<float> (16.0f,  64.0f, 210.0f, 392.0f);
    const auto bayEq  = juce::Rectangle<float> (236.0f, 64.0f, 300.0f, 392.0f);
    const auto bayDyn = juce::Rectangle<float> (546.0f, 64.0f, 306.0f, 392.0f);
    const auto bayOut = juce::Rectangle<float> (862.0f, 64.0f, 82.0f,  392.0f);

    const juce::Colour preAccent = (preModel == 0) ? juce::Colour (0xff2d82c4)
                                 : ((preModel == 1) ? juce::Colour (0xffd48926) : juce::Colour (0xffc43838));
    const juce::Colour dynAccent = (dynMode == 0) ? juce::Colour (0xff2d82c4) : juce::Colour (0xff2f9958);

    drawBay (bayPre, "1. PREAMP & IRON", preAccent, preIn);
    drawBay (bayEq,  "2. HELIOS 69 EQ",  juce::Colour (0xffd48926), eqIn);
    drawBay (bayDyn, "3. DYNAMICS",      dynAccent, dynIn);
    drawBay (bayOut, "OUT",              juce::Colour (0xffb0853c), isActive);

    // --- BAY 1 LABELS & READOUT ---
    const float preAlpha = preIn ? 1.0f : 0.40f;
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
    g.setColour (juce::Colour (0xffe8e4d8).withAlpha (preAlpha));
    const float driveVal = apvts.getRawParameterValue ("preDrive")->load();
    const float trimVal  = apvts.getRawParameterValue ("preTrim")->load();
    g.drawText ("INPUT DRIVE  (+" + juce::String (driveVal, 1) + " dB)",
                24, preDriveKnob.getBottom() + 2, 194, 16, juce::Justification::centred);
    g.drawText ("PRE TRIM  (" + juce::String (trimVal >= 0.0f ? "+" : "") + juce::String (trimVal, 1) + " dB)",
                24, preTrimKnob.getBottom() + 2, 194, 16, juce::Justification::centred);

    const auto preBox = juce::Rectangle<float> (26.0f, 408.0f, 190.0f, 38.0f);
    g.setColour (juce::Colour (0xff12151a));
    g.fillRoundedRectangle (preBox, 5.0f);
    g.setColour (preAccent.withAlpha (0.45f));
    g.drawRoundedRectangle (preBox, 5.0f, 1.0f);
    const juce::String preSpec1 = (preModel == 0) ? "TELEFUNKEN V376"
                                : ((preModel == 1) ? "HELIOS TYPE 69" : "NEVE 1073 CLASS-A");
    const juce::String preSpec2 = (preModel == 0) ? "HAUFE HYST IRON / 24V CLEAN"
                                : ((preModel == 1) ? "LUSTRAPHONE HYST + 2128 SLEW" : "T1454 + M6 LO1166 HYSTERESIS");
    g.setFont (juce::Font (juce::FontOptions (9.8f, juce::Font::bold)));
    g.setColour (juce::Colour (0xfff6e2b8).withAlpha (preAlpha));
    g.drawText (preSpec1, juce::Rectangle<float> (preBox.getX(), preBox.getY() + 4.0f, preBox.getWidth(), 14.0f), juce::Justification::centred);
    g.setFont (juce::Font (juce::FontOptions (8.9f, juce::Font::bold)));
    g.setColour (juce::Colour (0xff9da5b2).withAlpha (preAlpha));
    g.drawText (preSpec2, juce::Rectangle<float> (preBox.getX(), preBox.getY() + 19.0f, preBox.getWidth(), 14.0f), juce::Justification::centred);

    // --- BAY 2 LABELS & READOUT ---
    const float eqAlpha = eqIn ? 1.0f : 0.40f;
    g.setFont (juce::Font (juce::FontOptions (10.0f, juce::Font::bold)));
    g.setColour (juce::Colour (0xffaeb6c2).withAlpha (eqAlpha));
    g.drawText ("HPF:", 246, 106, 34, 24, juce::Justification::centredLeft);

    const float bDb = apvts.getRawParameterValue ("bassDb")->load();
    const float mDb = apvts.getRawParameterValue ("midDb")->load();
    const float tDb = apvts.getRawParameterValue ("trebDb")->load();
    static constexpr std::array<const char*, 4> kBassTxt = { "60 Hz", "120 Hz", "250 Hz", "400 Hz" };
    static constexpr std::array<const char*, 7> kMidTxt  = { "0.7 kHz", "1.0 kHz", "1.4 kHz", "2.8 kHz", "3.5 kHz", "4.5 kHz", "6.0 kHz" };

    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
    g.setColour (juce::Colour (0xffe8e4d8).withAlpha (eqAlpha));
    g.drawText ("BASS",     bassGainKnob.getX() - 4, bassGainKnob.getBottom() + 1, bassGainKnob.getWidth() + 8, 15, juce::Justification::centred);
    g.drawText ("MID",      midGainKnob.getX()  - 4, midGainKnob.getBottom()  + 1, midGainKnob.getWidth()  + 8, 15, juce::Justification::centred);
    g.drawText ("10k SHELF", trebGainKnob.getX() - 6, trebGainKnob.getBottom() + 1, trebGainKnob.getWidth() + 12, 15, juce::Justification::centred);

    g.setFont (juce::Font (juce::FontOptions (9.6f, juce::Font::bold)));
    g.setColour (juce::Colour (0xff9bc8f0).withAlpha (eqAlpha));
    g.drawText ((bDb >= 0.0f ? "+" : "") + juce::String (bDb, 1) + " dB",
                bassGainKnob.getX() - 4, bassGainKnob.getBottom() + 16, bassGainKnob.getWidth() + 8, 13, juce::Justification::centred);
    g.setColour (juce::Colour (0xffffcb74).withAlpha (eqAlpha));
    g.drawText ((mDb >= 0.0f ? "+" : "") + juce::String (mDb, 1) + " dB",
                midGainKnob.getX() - 4, midGainKnob.getBottom() + 16, midGainKnob.getWidth() + 8, 13, juce::Justification::centred);
    g.setColour (juce::Colour (0xffff9090).withAlpha (eqAlpha));
    g.drawText ((tDb >= 0.0f ? "+" : "") + juce::String (tDb, 1) + " dB",
                trebGainKnob.getX() - 4, trebGainKnob.getBottom() + 16, trebGainKnob.getWidth() + 8, 13, juce::Justification::centred);

    g.setColour (juce::Colour (0xffd5dbe4).withAlpha (eqAlpha));
    g.drawText (kBassTxt[static_cast<size_t> (bassFreqIdx)],
                bassFreqKnob.getX() - 6, bassFreqKnob.getBottom() + 2, bassFreqKnob.getWidth() + 12, 15, juce::Justification::centred);
    g.drawText (kMidTxt[static_cast<size_t> (midFreqIdx)],
                midFreqKnob.getX() - 6, midFreqKnob.getBottom() + 2, midFreqKnob.getWidth() + 12, 15, juce::Justification::centred);

    const auto eqBox = juce::Rectangle<float> (248.0f, 388.0f, 276.0f, 58.0f);
    g.setColour (juce::Colour (0xff12151a));
    g.fillRoundedRectangle (eqBox, 5.0f);
    g.setColour (juce::Colour (0xff6e5224).withAlpha (0.65f));
    g.drawRoundedRectangle (eqBox, 5.0f, 1.0f);
    const juce::String midModeTxt = (mDb > 1.0f) ? "MID PEAK + INDUCTOR CORE SAT"
                                  : ((mDb < -0.5f) ? "MID TROUGH (WIDE PASSIVE CUT)" : "MID FLAT (UNITY BYPASS)");
    g.setFont (juce::Font (juce::FontOptions (9.6f, juce::Font::bold)));
    g.setColour (juce::Colour (0xfff6e2b8).withAlpha (eqAlpha));
    g.drawText ("HELIOS PASSIVE LC TOPOLOGY (CONTINUOUS)", juce::Rectangle<float> (eqBox.getX(), eqBox.getY() + 7.0f, eqBox.getWidth(), 14.0f), juce::Justification::centred);
    g.setFont (juce::Font (juce::FontOptions (9.0f, juce::Font::bold)));
    g.setColour (juce::Colour (0xffffc66d).withAlpha (eqAlpha));
    g.drawText (midModeTxt, juce::Rectangle<float> (eqBox.getX(), eqBox.getY() + 24.0f, eqBox.getWidth(), 14.0f), juce::Justification::centred);
    g.setColour (juce::Colour (0xff9da5b2).withAlpha (eqAlpha));
    g.drawText ("ZERO CRAMPING 10 kHz SHELF  |  ZERO GAIN CHOKE", juce::Rectangle<float> (eqBox.getX(), eqBox.getY() + 39.0f, eqBox.getWidth(), 14.0f), juce::Justification::centred);

    // --- BAY 3: ANALOG VU METER & DYNAMICS LABELS ---
    drawAnalogVuMeter (g, juce::Rectangle<float> (558.0f, 142.0f, 282.0f, 112.0f));

    const float dynAlpha = dynIn ? 1.0f : 0.40f;
    g.setFont (juce::Font (juce::FontOptions (9.8f, juce::Font::bold)));
    g.setColour (juce::Colour (0xffe8e4d8).withAlpha (dynAlpha));
    g.drawText (dynMode == 0 ? "PEAK RED" : "DRIVE",
                peakRedKnob.getX() - 4, peakRedKnob.getBottom() + 2, peakRedKnob.getWidth() + 8, 15, juce::Justification::centred);
    g.drawText ("MAKEUP",
                makeupKnob.getX() - 4, makeupKnob.getBottom() + 2, makeupKnob.getWidth() + 8, 15, juce::Justification::centred);
    g.drawText (dynMode == 0 ? "HF CONT" : "RECOVERY",
                ctrl3Knob.getX() - 6, ctrl3Knob.getBottom() + 2, ctrl3Knob.getWidth() + 12, 15, juce::Justification::centred);
    g.drawText ("MIX %",
                mixKnob.getX() - 4, mixKnob.getBottom() + 2, mixKnob.getWidth() + 8, 15, juce::Justification::centred);

    const auto dynBox = juce::Rectangle<float> (558.0f, 408.0f, 282.0f, 38.0f);
    g.setColour (juce::Colour (0xff12151a));
    g.fillRoundedRectangle (dynBox, 5.0f);
    g.setColour (dynAccent.withAlpha (0.50f));
    g.drawRoundedRectangle (dynBox, 5.0f, 1.0f);
    g.setFont (juce::Font (juce::FontOptions (9.6f, juce::Font::bold)));
    g.setColour (juce::Colour (0xfff6e2b8).withAlpha (dynAlpha));
    g.drawText (dynMode == 0 ? "UREI LA-3A  (STEREO-LINKED)" : "GREEN VARI-MU  (436B / RS124)",
                juce::Rectangle<float> (dynBox.getX(), dynBox.getY() + 4.0f, dynBox.getWidth(), 14.0f), juce::Justification::centred);
    g.setFont (juce::Font (juce::FontOptions (8.9f, juce::Font::bold)));
    g.setColour (juce::Colour (0xff9da5b2).withAlpha (dynAlpha));
    g.drawText (dynMode == 0 ? "T4B OPTO + B11148 HYST IRON" : "6BC8 VARI-MU GRIT + CV THUMP + HYST IRON",
                juce::Rectangle<float> (dynBox.getX(), dynBox.getY() + 19.0f, dynBox.getWidth(), 14.0f), juce::Justification::centred);

    // --- BAY 4: MASTER OUTPUT READOUT & PEAK LED ---
    const float outDbVal = apvts.getRawParameterValue ("outDb")->load();
    const bool clipping = (peakHoldLevel >= 0.98f);
    g.setColour (clipping ? juce::Colour (0xffff2c2c) : juce::Colour (0xff2b3038));
    g.fillEllipse (920.0f, 75.0f, 10.0f, 10.0f);
    g.setColour (juce::Colour (0xff58606d));
    g.drawEllipse (920.0f, 75.0f, 10.0f, 10.0f, 1.0f);

    const auto outReadBox = juce::Rectangle<float> (870.0f, 412.0f, 66.0f, 32.0f);
    g.setColour (juce::Colour (0xff12151a));
    g.fillRoundedRectangle (outReadBox, 4.0f);
    g.setColour (juce::Colour (0xff6e5a33));
    g.drawRoundedRectangle (outReadBox, 4.0f, 1.0f);
    g.setColour (juce::Colour (0xfff7e3b2));
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
    g.drawText ((outDbVal >= 0.0f ? "+" : "") + juce::String (outDbVal, 1) + " dB",
                outReadBox.toNearestInt(), juce::Justification::centred);

    // 5. Bottom Live Signal Flow Footer Bar
    const auto flowBar = juce::Rectangle<float> (16.0f, 466.0f, w - 32.0f, 26.0f);
    g.setColour (juce::Colour (0xff15181d));
    g.fillRoundedRectangle (flowBar, 6.0f);
    g.setColour (juce::Colour (0xffb0853c));
    g.drawRoundedRectangle (flowBar, 6.0f, 1.0f);

    juce::String flowStr = "SIGNAL FLOW:  IN";
    if (phaseInv) flowStr += " -> [PHASE 180]";
    if (preIn)    flowStr += " -> [" + preSpec1 + "]";
    if (eqIn)     flowStr += " -> [HELIOS 69 EQ]";
    if (dynIn)    flowStr += " -> [" + juce::String (dynMode == 0 ? "LA-3A" : "GREEN VARI-MU") + "]";
    flowStr += " -> OUT";

    g.setColour (isActive ? juce::Colour (0xfff7e3b2) : juce::Colour (0xff8a8372));
    g.setFont (juce::Font (juce::FontOptions (10.1f, juce::Font::bold)));
    g.drawText (isActive ? flowStr : "TRUE BYPASS  (CLICK ACTIVE TO ENGAGE)",
                flowBar.toNearestInt(), juce::Justification::centred);
}

void BarloStudioStrip69AudioProcessorEditor::resized()
{
    // Top Utility Bar
    os2xBtn.setBounds   (538, 22, 34, 24);
    os4xBtn.setBounds   (574, 22, 34, 24);
    os8xBtn.setBounds   (610, 22, 34, 24);
    autoHqBtn.setBounds (652, 22, 130, 24);
    phaseBtn.setBounds  (790, 22, 72, 24);
    activeBtn.setBounds (868, 22, 66, 24);

    // Bay 1: Preamp & Transformers
    preInBtn.setBounds       (182, 69, 36, 22);
    preV376Btn.setBounds     (26,  106, 60, 24);
    preHeliosBtn.setBounds   (90,  106, 62, 24);
    pre1073Btn.setBounds     (156, 106, 60, 24);
    preDriveKnob.setBounds   (78,  148, 86, 86);
    preAutoGainBtn.setBounds (46,  264, 150, 24);
    preTrimKnob.setBounds    (86,  304, 70, 70);

    // Bay 2: Helios 69 Continuous Inductor EQ
    eqInBtn.setBounds      (492, 69, 36, 22);
    hpfOffBtn.setBounds    (284, 106, 54, 24);
    hpf45Btn.setBounds     (342, 106, 58, 24);
    hpf80Btn.setBounds     (404, 106, 58, 24);
    hpf110Btn.setBounds    (466, 106, 58, 24);

    bassGainKnob.setBounds (250, 148, 76, 76);
    midGainKnob.setBounds  (348, 148, 76, 76);
    trebGainKnob.setBounds (446, 148, 76, 76);

    bassFreqKnob.setBounds (254, 274, 68, 68);
    midFreqKnob.setBounds  (352, 274, 68, 68);
    eqFlatBtn.setBounds    (448, 296, 72, 26);

    // Bay 3: Dynamics + Analog VU Meter
    dynInBtn.setBounds    (808, 69, 36, 22);
    dynLa3aBtn.setBounds  (558, 106, 82, 24);
    dynGreenBtn.setBounds (644, 106, 112, 24);
    dynAltBtn.setBounds   (760, 106, 80, 24);

    vuGrBtn.setBounds     (584, 262, 74, 22);
    vuOutBtn.setBounds    (664, 262, 74, 22);
    vuInBtn.setBounds     (744, 262, 74, 22);

    peakRedKnob.setBounds (556, 304, 66, 66);
    makeupKnob.setBounds  (630, 304, 66, 66);
    ctrl3Knob.setBounds   (704, 304, 66, 66);
    mixKnob.setBounds     (778, 304, 66, 66);

    // Bay 4: Master Console Fader
    outFader.setBounds    (875, 112, 56, 286);
}
