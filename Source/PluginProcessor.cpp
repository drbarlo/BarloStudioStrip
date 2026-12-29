#include "PluginProcessor.h"
#include "PluginEditor.h"

BarloStudioStrip69AudioProcessor::BarloStudioStrip69AudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
    preInParam       = apvts.getRawParameterValue ("preIn");
    preModelParam    = apvts.getRawParameterValue ("preModel");
    preDriveParam    = apvts.getRawParameterValue ("preDrive");
    preAutoGainParam = apvts.getRawParameterValue ("preAutoGain");
    preTrimParam     = apvts.getRawParameterValue ("preTrim");

    eqInParam        = apvts.getRawParameterValue ("eqIn");
    hpfIdxParam      = apvts.getRawParameterValue ("hpfIdx");
    bassFreqParam    = apvts.getRawParameterValue ("bassFreq");
    bassDbParam      = apvts.getRawParameterValue ("bassDb");
    midFreqParam     = apvts.getRawParameterValue ("midFreq");
    midDbParam       = apvts.getRawParameterValue ("midDb");
    trebDbParam      = apvts.getRawParameterValue ("trebDb");

    dynInParam       = apvts.getRawParameterValue ("dynIn");
    dynModeParam     = apvts.getRawParameterValue ("dynMode");
    peakRedParam     = apvts.getRawParameterValue ("peakRed");
    makeupDbParam    = apvts.getRawParameterValue ("makeupDb");
    ctrl3Param       = apvts.getRawParameterValue ("ctrl3");
    altSwitchParam   = apvts.getRawParameterValue ("altSwitch");
    mixParam         = apvts.getRawParameterValue ("dynMix");

    phaseInvParam    = apvts.getRawParameterValue ("phaseInv");
    outDbParam       = apvts.getRawParameterValue ("outDb");
    activeParam      = apvts.getRawParameterValue ("active");
    osModeParam      = apvts.getRawParameterValue ("osMode");
    autoHqParam      = apvts.getRawParameterValue ("autoHqRender");
}

juce::AudioProcessorValueTreeState::ParameterLayout BarloStudioStrip69AudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // 1. Preamp & Transformers
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("preIn", 1), "Preamp In", true));
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("preModel", 1),
        "Preamp Model",
        juce::StringArray { "V376", "HELIOS 69", "NEVE 1073" },
        1)); // Default: HELIOS 69
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("preDrive", 1), "Input Drive",
        juce::NormalisableRange<float> (0.0f, 24.0f, 0.1f), 4.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("preAutoGain", 1), "Preamp Auto-Gain", true));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("preTrim", 1), "Preamp Trim",
        juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    // 2. Helios 69 Continuous Inductor EQ
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("eqIn", 1), "EQ In", true));
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("hpfIdx", 1),
        "HPF Frequency",
        juce::StringArray { "OFF", "45 Hz", "80 Hz", "110 Hz" },
        0));
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("bassFreq", 1),
        "Bass Frequency",
        juce::StringArray { "60 Hz", "120 Hz", "250 Hz", "400 Hz" },
        1)); // Default: 120 Hz
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("bassDb", 1), "Bass Gain",
        juce::NormalisableRange<float> (-15.0f, 15.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("midFreq", 1),
        "Mid Frequency",
        juce::StringArray { "0.7 kHz", "1.0 kHz", "1.4 kHz", "2.8 kHz", "3.5 kHz", "4.5 kHz", "6.0 kHz" },
        2)); // Default: 1.4 kHz
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("midDb", 1), "Mid Gain",
        juce::NormalisableRange<float> (-15.0f, 15.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("trebDb", 1), "Treble 10k Gain",
        juce::NormalisableRange<float> (-15.0f, 15.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    // 3. Single Selectable Dynamics Slot (LA-3A / GREEN VARI-MU)
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("dynIn", 1), "Dynamics In", true));
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("dynMode", 1),
        "Dynamics Topology",
        juce::StringArray { "LA-3A", "GREEN VARI-MU" },
        0)); // Default: LA-3A
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("peakRed", 1), "Peak Reduction / Drive",
        juce::NormalisableRange<float> (0.0f, 10.0f, 0.05f), 3.0f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("makeupDb", 1), "Makeup Gain",
        juce::NormalisableRange<float> (-12.0f, 24.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("ctrl3", 1), "HF Contour / Recovery",
        juce::NormalisableRange<float> (0.0f, 10.0f, 0.05f), 2.5f));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("altSwitch", 1), "Limit / Fast Attack", false));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("dynMix", 1), "Dynamics Mix",
        juce::NormalisableRange<float> (0.0f, 100.0f, 0.5f), 100.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    // 4. Utility & Master
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("phaseInv", 1), "Phase Invert", false));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID ("outDb", 1), "Master Output",
        juce::NormalisableRange<float> (-18.0f, 12.0f, 0.1f), 0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("active", 1), "Strip Active", true));
    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID ("osMode", 1),
        "Live Oversampling",
        juce::StringArray { "2x", "4x", "8x" },
        0));
    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID ("autoHqRender", 1), "Auto 8x Mixdown", true));

    return { params.begin(), params.end() };
}

bool BarloStudioStrip69AudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto mainOut = layouts.getMainOutputChannelSet();
    const auto mainIn  = layouts.getMainInputChannelSet();

    if (mainOut != juce::AudioChannelSet::mono() && mainOut != juce::AudioChannelSet::stereo())
        return false;

    return mainOut == mainIn;
}

void BarloStudioStrip69AudioProcessor::resetSmoothersForRate (double osRate)
{
    smoothDriveDb.reset (osRate, 0.015);
    smoothDriveDb.setCurrentAndTargetValue (preDriveParam->load());

    smoothPreTrim.reset (osRate, 0.015);
    smoothPreTrim.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (preTrimParam->load()));

    smoothBassDb.reset (osRate, 0.015);
    smoothBassDb.setCurrentAndTargetValue (bassDbParam->load());

    smoothMidDb.reset (osRate, 0.015);
    smoothMidDb.setCurrentAndTargetValue (midDbParam->load());

    smoothTrebDb.reset (osRate, 0.015);
    smoothTrebDb.setCurrentAndTargetValue (trebDbParam->load());

    smoothPeakRed.reset (osRate, 0.015);
    smoothPeakRed.setCurrentAndTargetValue (peakRedParam->load() * 0.1f);

    smoothMakeupLin.reset (osRate, 0.015);
    smoothMakeupLin.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (makeupDbParam->load()));

    smoothCtrl3.reset (osRate, 0.015);
    smoothCtrl3.setCurrentAndTargetValue (ctrl3Param->load() * 0.1f);

    smoothMix.reset (osRate, 0.015);
    smoothMix.setCurrentAndTargetValue (mixParam->load() * 0.01f);

    smoothOutGain.reset (osRate, 0.015);
    smoothOutGain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (outDbParam->load()));
}

void BarloStudioStrip69AudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    const int numChInt = juce::jlimit (1, 2, getTotalNumInputChannels());
    const auto numCh = static_cast<size_t> (numChInt);
    const int maxBlock = std::max (1, samplesPerBlock);

    dryBuffer.setSize (numChInt, maxBlock, false, true, true);

    for (int idx = 0; idx < 3; ++idx)
    {
        const auto stages = static_cast<size_t> (idx + 1);
        oversamplers[static_cast<size_t> (idx)] = std::make_unique<juce::dsp::Oversampling<float>> (
            numCh,
            stages,
            juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR,
            true);
        oversamplers[static_cast<size_t> (idx)]->initProcessing (static_cast<size_t> (maxBlock));

        const double osRate = sampleRate * static_cast<double> (oversamplers[static_cast<size_t> (idx)]->getOversamplingFactor());
        osRates[static_cast<size_t> (idx)] = osRate;
        engines[static_cast<size_t> (idx)].prepare (osRate);
    }

    setLatencySamples (static_cast<int> (std::round (oversamplers[1]->getLatencyInSamples())));

    activeOsIndex = juce::jlimit (0, 2, static_cast<int> (std::round (osModeParam->load())));
    if (autoHqParam->load() > 0.5f && isNonRealtime())
        activeOsIndex = 2;

    lastPreModel = juce::jlimit (0, 2, static_cast<int> (std::round (preModelParam->load())));
    lastDynMode  = juce::jlimit (0, 1, static_cast<int> (std::round (dynModeParam->load())));
    lastPreIn    = (preInParam->load() > 0.5f);
    lastEqIn     = (eqInParam->load() > 0.5f);
    lastDynIn    = (dynInParam->load() > 0.5f);

    resetSmoothersForRate (osRates[static_cast<size_t> (activeOsIndex)]);

    smoothBypassMix.reset (sampleRate, 0.010);
    smoothBypassMix.setCurrentAndTargetValue (activeParam->load() > 0.5f ? 1.0f : 0.0f);

    grDbAtomic.store (0.0f, std::memory_order_relaxed);
    inVuDbAtomic.store (-60.0f, std::memory_order_relaxed);
    outVuDbAtomic.store (-60.0f, std::memory_order_relaxed);
    outPeakAtomic.store (0.0f, std::memory_order_relaxed);
}

void BarloStudioStrip69AudioProcessor::releaseResources()
{
    for (int idx = 0; idx < 3; ++idx)
    {
        engines[static_cast<size_t> (idx)].reset();
        if (oversamplers[static_cast<size_t> (idx)] != nullptr)
            oversamplers[static_cast<size_t> (idx)]->reset();
    }
    grDbAtomic.store (0.0f, std::memory_order_relaxed);
}

void BarloStudioStrip69AudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                                     juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);
    juce::ScopedNoDenormals noDenormals;

    const int totalNumInputChannels  = getTotalNumInputChannels();
    const int totalNumOutputChannels = getTotalNumOutputChannels();
    const int numSamples = buffer.getNumSamples();

    for (int i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, numSamples);

    if (numSamples == 0 || oversamplers[0] == nullptr)
        return;

    const int numChannels = juce::jlimit (1, 2, totalNumInputChannels);

    // Measure Input VU RMS before processing (0 VU = -18 dBFS analog studio calibration!)
    double inSumSq = 0.0;
    for (int ch = 0; ch < numChannels; ++ch)
    {
        const float* r = buffer.getReadPointer (ch);
        for (int s = 0; s < numSamples; ++s)
            inSumSq += static_cast<double> (r[s]) * static_cast<double> (r[s]);
    }
    const float inRms = static_cast<float> (std::sqrt (inSumSq / std::max (1, numSamples * numChannels)));
    const float inVuDb = juce::Decibels::gainToDecibels (inRms, -80.0f) + 18.0f; // 0 VU = -18 dBFS
    inVuDbAtomic.store (inVuDb, std::memory_order_relaxed);

    int desiredOsIndex = juce::jlimit (0, 2, static_cast<int> (std::round (osModeParam->load())));
    if (autoHqParam->load() > 0.5f && isNonRealtime())
        desiredOsIndex = 2;

    if (desiredOsIndex != activeOsIndex)
    {
        activeOsIndex = desiredOsIndex;
        oversamplers[static_cast<size_t> (activeOsIndex)]->reset();
        engines[static_cast<size_t> (activeOsIndex)].reset();
        resetSmoothersForRate (osRates[static_cast<size_t> (activeOsIndex)]);
    }

    const bool preIn       = (preInParam->load() > 0.5f);
    const int  preModel    = juce::jlimit (0, 2, static_cast<int> (std::round (preModelParam->load())));
    const bool preAutoGain = (preAutoGainParam->load() > 0.5f);

    const bool eqIn        = (eqInParam->load() > 0.5f);
    const int  hpfIdx      = juce::jlimit (0, 3, static_cast<int> (std::round (hpfIdxParam->load())));
    const int  bassFreqIdx = juce::jlimit (0, 3, static_cast<int> (std::round (bassFreqParam->load())));
    const int  midFreqIdx  = juce::jlimit (0, 6, static_cast<int> (std::round (midFreqParam->load())));

    const bool dynIn       = (dynInParam->load() > 0.5f);
    const int  dynMode     = juce::jlimit (0, 1, static_cast<int> (std::round (dynModeParam->load())));
    const bool altSwitch   = (altSwitchParam->load() > 0.5f);

    const bool phaseInv    = (phaseInvParam->load() > 0.5f);
    const bool isActive    = (activeParam->load() > 0.5f);

    auto& activeOs  = *oversamplers[static_cast<size_t> (activeOsIndex)];
    auto& activeEng = engines[static_cast<size_t> (activeOsIndex)];

    if (preModel != lastPreModel || preIn != lastPreIn)
    {
        for (auto& p : activeEng.pre)
            p.reset();
        lastPreModel = preModel;
        lastPreIn = preIn;
    }
    if (eqIn != lastEqIn)
    {
        for (auto& eq : activeEng.eq)
            eq.reset();
        lastEqIn = eqIn;
    }
    if (dynMode != lastDynMode || dynIn != lastDynIn)
    {
        activeEng.dyn.reset();
        lastDynMode = dynMode;
        lastDynIn = dynIn;
    }

    smoothDriveDb.setTargetValue   (preDriveParam->load());
    smoothPreTrim.setTargetValue   (juce::Decibels::decibelsToGain (preTrimParam->load()));
    smoothBassDb.setTargetValue    (bassDbParam->load());
    smoothMidDb.setTargetValue     (midDbParam->load());
    smoothTrebDb.setTargetValue    (trebDbParam->load());
    smoothPeakRed.setTargetValue   (juce::jlimit (0.0f, 1.0f, peakRedParam->load() * 0.1f));
    smoothMakeupLin.setTargetValue (juce::Decibels::decibelsToGain (makeupDbParam->load()));
    smoothCtrl3.setTargetValue     (juce::jlimit (0.0f, 1.0f, ctrl3Param->load() * 0.1f));
    smoothMix.setTargetValue       (juce::jlimit (0.0f, 1.0f, mixParam->load() * 0.01f));
    smoothOutGain.setTargetValue   (juce::Decibels::decibelsToGain (outDbParam->load()));
    smoothBypassMix.setTargetValue (isActive ? 1.0f : 0.0f);

    const bool needsDryMix = (! isActive) || smoothBypassMix.isSmoothing();
    if (needsDryMix && dryBuffer.getNumSamples() >= numSamples && dryBuffer.getNumChannels() >= numChannels)
    {
        for (int ch = 0; ch < numChannels; ++ch)
            dryBuffer.copyFrom (ch, 0, buffer, ch, 0, numSamples);
    }

    juce::dsp::AudioBlock<float> baseBlock (buffer.getArrayOfWritePointers(),
                                            static_cast<size_t> (numChannels),
                                            static_cast<size_t> (numSamples));
    auto osBlock = activeOs.processSamplesUp (baseBlock);
    const auto osNumSamples = static_cast<int> (osBlock.getNumSamples());

    const float polSign = phaseInv ? -1.0f : 1.0f;
    float* ptr0 = osBlock.getChannelPointer (0);
    float* ptr1 = (numChannels > 1) ? osBlock.getChannelPointer (1) : nullptr;
    float maxGrAbs = 0.0f;

    for (int s = 0; s < osNumSamples; ++s)
    {
        const float driveDb   = smoothDriveDb.getNextValue();
        const float preTrim   = smoothPreTrim.getNextValue();
        const float bassDb    = smoothBassDb.getNextValue();
        const float midDb     = smoothMidDb.getNextValue();
        const float trebDb    = smoothTrebDb.getNextValue();
        const float peakRed01 = smoothPeakRed.getNextValue();
        const float makeupLin = smoothMakeupLin.getNextValue();
        const float ctrl3_01  = smoothCtrl3.getNextValue();
        const float mix01     = smoothMix.getNextValue();
        const float outGain   = smoothOutGain.getNextValue();

        float chSmp[2] = { ptr0[s] * polSign, (ptr1 != nullptr) ? (ptr1[s] * polSign) : 0.0f };

        if (preIn)
        {
            for (int c = 0; c < numChannels; ++c)
                chSmp[c] = activeEng.pre[static_cast<size_t> (c)].process (chSmp[c], preModel, driveDb, preTrim, preAutoGain);
        }

        if (eqIn)
        {
            for (int c = 0; c < numChannels; ++c)
                chSmp[c] = activeEng.eq[static_cast<size_t> (c)].process (chSmp[c], hpfIdx, bassFreqIdx, bassDb,
                                                                          midFreqIdx, midDb, trebDb);
        }

        if (dynIn)
        {
            activeEng.dyn.processStereoSample (chSmp, numChannels, dynMode, peakRed01, makeupLin,
                                               ctrl3_01, altSwitch, mix01);
            maxGrAbs = std::max (maxGrAbs, -activeEng.dyn.getLastGrDb());
        }

        ptr0[s] = chSmp[0] * outGain;
        if (ptr1 != nullptr)
            ptr1[s] = chSmp[1] * outGain;
    }

    activeOs.processSamplesDown (baseBlock);

    if (needsDryMix && dryBuffer.getNumSamples() >= numSamples && dryBuffer.getNumChannels() >= numChannels)
    {
        for (int s = 0; s < numSamples; ++s)
        {
            const float wet = smoothBypassMix.getNextValue();
            const float dry = 1.0f - wet;
            for (int ch = 0; ch < numChannels; ++ch)
            {
                float* outPtr = buffer.getWritePointer (ch);
                const float* dryPtr = dryBuffer.getReadPointer (ch);
                outPtr[s] = outPtr[s] * wet + dryPtr[s] * dry;
            }
        }
    }
    else
    {
        smoothBypassMix.skip (numSamples);
    }

    // Measure Output VU RMS & Peak
    double outSumSq = 0.0;
    float outPk = 0.0f;
    for (int ch = 0; ch < numChannels; ++ch)
    {
        const float* r = buffer.getReadPointer (ch);
        for (int s = 0; s < numSamples; ++s)
        {
            const float v = r[s];
            outSumSq += static_cast<double> (v) * static_cast<double> (v);
            outPk = std::max (outPk, std::abs (v));
        }
    }
    const float outRms = static_cast<float> (std::sqrt (outSumSq / std::max (1, numSamples * numChannels)));
    const float outVuDb = juce::Decibels::gainToDecibels (outRms, -80.0f) + 18.0f;

    grDbAtomic.store    ((isActive && dynIn) ? -maxGrAbs : 0.0f, std::memory_order_relaxed);
    outVuDbAtomic.store (outVuDb, std::memory_order_relaxed);
    outPeakAtomic.store (outPk, std::memory_order_relaxed);
}

juce::AudioProcessorEditor* BarloStudioStrip69AudioProcessor::createEditor()
{
    return new BarloStudioStrip69AudioProcessorEditor (*this);
}

void BarloStudioStrip69AudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void BarloStudioStrip69AudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new BarloStudioStrip69AudioProcessor();
}
