#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "StudioStrip69DSP.h"
#include <array>
#include <atomic>
#include <memory>

class BarloStudioStrip69AudioProcessor : public juce::AudioProcessor
{
public:
    BarloStudioStrip69AudioProcessor();
    ~BarloStudioStrip69AudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }

    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.05; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getAPVTS() { return apvts; }
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    float getLiveGrDb()     const noexcept { return grDbAtomic.load (std::memory_order_relaxed); }
    float getLiveInVuDb()   const noexcept { return inVuDbAtomic.load (std::memory_order_relaxed); }
    float getLiveOutVuDb()  const noexcept { return outVuDbAtomic.load (std::memory_order_relaxed); }
    float getLiveOutPeak()  const noexcept { return outPeakAtomic.load (std::memory_order_relaxed); }

private:
    void resetSmoothersForRate (double osRate);

    juce::AudioProcessorValueTreeState apvts;

    // Preamp parameters
    std::atomic<float>* preInParam       = nullptr;
    std::atomic<float>* preModelParam    = nullptr; // 0=V376, 1=HELIOS 69, 2=NEVE 1073
    std::atomic<float>* preDriveParam    = nullptr; // 0..24 dB
    std::atomic<float>* preAutoGainParam = nullptr; // bool
    std::atomic<float>* preTrimParam     = nullptr; // -12..+12 dB

    // Helios 69 EQ parameters
    std::atomic<float>* eqInParam       = nullptr;
    std::atomic<float>* hpfIdxParam     = nullptr; // 0=OFF, 1=45, 2=80, 3=110 Hz
    std::atomic<float>* bassFreqParam   = nullptr; // 0=60, 1=120, 2=250, 3=400 Hz
    std::atomic<float>* bassDbParam     = nullptr; // -15..+15 dB
    std::atomic<float>* midFreqParam    = nullptr; // 0..6 (0.7..6.0 kHz)
    std::atomic<float>* midDbParam      = nullptr; // -15..+15 dB
    std::atomic<float>* trebDbParam     = nullptr; // -15..+15 dB (10 kHz)

    // Dynamics parameters
    std::atomic<float>* dynInParam      = nullptr;
    std::atomic<float>* dynModeParam    = nullptr; // 0=LA-3A, 1=GREEN VARI-MU
    std::atomic<float>* peakRedParam    = nullptr; // 0..10
    std::atomic<float>* makeupDbParam   = nullptr; // -12..+24 dB
    std::atomic<float>* ctrl3Param      = nullptr; // 0..10 (LA-3A HF Contour / Green Recovery)
    std::atomic<float>* altSwitchParam  = nullptr; // LA-3A COMP/LIMIT | Green STD/FAST ATK
    std::atomic<float>* mixParam        = nullptr; // 0..100 %

    // Utility & Master parameters
    std::atomic<float>* phaseInvParam   = nullptr;
    std::atomic<float>* outDbParam      = nullptr; // -18..+12 dB
    std::atomic<float>* activeParam     = nullptr;
    std::atomic<float>* osModeParam     = nullptr; // 0=2x, 1=4x, 2=8x
    std::atomic<float>* autoHqParam     = nullptr;

    // Smoothers
    juce::SmoothedValue<float> smoothDriveDb;
    juce::SmoothedValue<float> smoothPreTrim;
    juce::SmoothedValue<float> smoothBassDb;
    juce::SmoothedValue<float> smoothMidDb;
    juce::SmoothedValue<float> smoothTrebDb;
    juce::SmoothedValue<float> smoothPeakRed;
    juce::SmoothedValue<float> smoothMakeupLin;
    juce::SmoothedValue<float> smoothCtrl3;
    juce::SmoothedValue<float> smoothMix;
    juce::SmoothedValue<float> smoothOutGain;
    juce::SmoothedValue<float> smoothBypassMix;

    std::array<std::unique_ptr<juce::dsp::Oversampling<float>>, 3> oversamplers;
    std::array<StripEngine, 3> engines;
    std::array<double, 3> osRates { 88200.0, 176400.0, 352800.0 };

    int  activeOsIndex = 0;
    int  lastPreModel  = 0;
    int  lastDynMode   = 0;
    bool lastPreIn     = true;
    bool lastEqIn      = true;
    bool lastDynIn     = true;

    juce::AudioBuffer<float> dryBuffer;

    std::atomic<float> grDbAtomic    { 0.0f };
    std::atomic<float> inVuDbAtomic  { -60.0f };
    std::atomic<float> outVuDbAtomic { -60.0f };
    std::atomic<float> outPeakAtomic { 0.0f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BarloStudioStrip69AudioProcessor)
};
