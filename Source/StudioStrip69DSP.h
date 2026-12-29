#pragma once

#include <array>
#include <cmath>
#include <algorithm>

/**
 * Dr. Barlo Studio Strip 69 v1.0 - Pure Algorithmic White-Box Analog Console Channel Strip
 *
 * Signal Flow: INPUT -> [PHASE] -> [PREAMP & TRANSFORMERS] -> [HELIOS 69 CONTINUOUS EQ] -> [DYNAMICS: LA-3A / GREEN VARI-MU] -> [OUT TRIM]
 *
 * Zero static IRs, zero neural weights, zero treble/gain choke points:
 *   1. Selectable Vintage Preamp & Magnetic-Flux Transformer Stage (with Auto-Gain Compensation):
 *        - V376 (Telefunken/TAB V376, Haufe Balanced Iron, 24V Class-A):
 *            Highest headroom, widest bandwidth, ultra-tight bass, clean German broadcast authority.
 *        - HELIOS 69 (Lustraphone +20 dB Step-Up + 2128 Discrete Amp):
 *            Mid-forward rock grind, lively upper-mid edge, earlier dynamic grit when pushed.
 *        - NEVE 1073 (Marinair T1454 Mu-Metal In + BA283 Class-A + DC-Biased Gapped M6 SiFe LO1166 Out):
 *            Asymmetric 2nd-harmonic bloom, frequency-dependent LF magnetic flux weight, silky upper sheen.
 *   2. Continuous Helios Type 69 Passive Inductor EQ (Independent IN/OUT):
 *        - Smooth 2nd-order Butterworth HPF: OFF / 45 / 80 / 110 Hz
 *        - BASS: 60 / 120 / 250 / 400 Hz continuous -15..+15 dB boost/cut (proportional Q, zero flat-bypass loss)
 *        - MID:  0.7 / 1.0 / 1.4 / 2.8 / 3.5 / 4.5 / 6.0 kHz continuous -15..+15 dB
 *                (Helios Peak/Trough behavior: musical proportional Q + passive inductor core saturation on boosts!)
 *        - TREBLE: 10 kHz continuous analog high shelf (-15..+15 dB, zero Nyquist cramping at 2x/4x/8x OS)
 *   3. Single Selectable Stereo-Linked Dynamics Slot (Independent IN/OUT + Phase-Coherent Parallel MIX):
 *        - LA-3A: Authentic feedback T4B optical cell with dual-stage program-dependent release
 *                 (fast initial recovery + memory-dependent long tail) + HF Contour sidechain + 1176 Rev F/G
 *                 Class-AB output stage & B11148 output transformer mid-push (COMP / LIMIT).
 *        - GREEN VARI-MU (Altec 436B / Abbey Road RS124 Limiting Amp Topology):
 *                 Remote-cutoff 6BC8 dual-triode push-pull vari-mu progressive ratio (2:1 glue -> 15:1 limiting),
 *                 sidechain HPF, selectable STD (18ms) / FAST (5ms) attack, continuous RECOVERY (120ms..2.0s),
 *                 and gentle tube/iron warmth without muddying driven guitars.
 */

class StripOnePoleF
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float processLP (float x, float fc, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float clampedFc = std::min (std::max (fc, 8.0f), fs * 0.45f);
        const float g = std::tan (kPi * clampedFc / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float y = v + z;
        z = y + v;
        return y;
    }

    inline float processHP (float x, float fc, float fs) noexcept
    {
        return x - processLP (x, fc, fs);
    }

private:
    float z = 0.0f;
};

class StripSVF
{
public:
    void reset() noexcept { ic1 = 0.0f; ic2 = 0.0f; }

    // 2nd-order ZDF Butterworth HPF (Q = 0.7071)
    inline float processHP2 (float x, float fc, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        constexpr float k = 1.4142135623730950488f;
        const float clampedFc = std::min (std::max (fc, 15.0f), fs * 0.45f);
        const float g = std::tan (kPi * clampedFc / fs);
        const float a1 = 1.0f / (1.0f + g * (g + k));
        const float a2 = g * a1;
        const float a3 = g * a2;
        const float v3 = x - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0f * v1 - ic1;
        ic2 = 2.0f * v2 - ic2;
        return x - k * v1 - v2;
    }

    // ZDF Bell/Peak EQ with exact analog Q and zero-cramping BLT scaling
    inline float processPeak (float x, float fc, float Q, float gainDb, float fs) noexcept
    {
        if (std::abs (gainDb) < 0.01f)
            return x;
        constexpr float kPi = 3.14159265358979323846f;
        const float clampedFc = std::min (std::max (fc, 20.0f), fs * 0.45f);
        const float A = std::pow (10.0f, gainDb * 0.025f);
        const float g = std::tan (kPi * clampedFc / fs);
        const float k = 1.0f / (std::max (Q, 0.25f) * A);
        const float a1 = 1.0f / (1.0f + g * (g + k));
        const float a2 = g * a1;
        const float a3 = g * a2;
        const float v3 = x - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0f * v1 - ic1;
        ic2 = 2.0f * v2 - ic2;
        return x + k * (A * A - 1.0f) * v1;
    }

    // ZDF Bandpass (for inductor saturation & HF Contour sidechain)
    inline float processBP (float x, float fc, float Q, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float clampedFc = std::min (std::max (fc, 25.0f), fs * 0.45f);
        const float g = std::tan (kPi * clampedFc / fs);
        const float k = 1.0f / std::max (Q, 0.30f);
        const float a1 = 1.0f / (1.0f + g * (g + k));
        const float a2 = g * a1;
        const float a3 = g * a2;
        const float v3 = x - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0f * v1 - ic1;
        ic2 = 2.0f * v2 - ic2;
        return k * v1;
    }

    // 2nd-order smooth analog High Shelf (exact unity at 0 dB)
    inline float processHighShelf (float x, float fc, float gainDb, float fs) noexcept
    {
        if (std::abs (gainDb) < 0.01f)
            return x;
        constexpr float kPi = 3.14159265358979323846f;
        constexpr float k = 1.48f; // Gentle passive Helios shelf slope (zero ringing)
        const float clampedFc = std::min (std::max (fc, 500.0f), fs * 0.44f);
        const float A = std::pow (10.0f, gainDb * 0.025f);
        const float g = std::tan (kPi * clampedFc / fs) * std::sqrt (A);
        const float a1 = 1.0f / (1.0f + g * (g + k));
        const float a2 = g * a1;
        const float a3 = g * a2;
        const float v3 = x - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0f * v1 - ic1;
        ic2 = 2.0f * v2 - ic2;
        return (A * A) * x + k * (1.0f - A) * A * v1 + (1.0f - A * A) * v2;
    }

private:
    float ic1 = 0.0f;
    float ic2 = 0.0f;
};

class StripShelf1Pole
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float processLowShelf (float x, float fc, float gainDb, float fs) noexcept
    {
        if (std::abs (gainDb) < 0.01f)
            return x;
        constexpr float kPi = 3.14159265358979323846f;
        const float G = std::pow (10.0f, gainDb * 0.05f);
        const float sqG = std::sqrt (G);
        const float fcEff = std::min (std::max (fc * sqG, 20.0f), fs * 0.45f);
        const float g = std::tan (kPi * fcEff / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float lp = v + z;
        z = lp + v;
        return G * lp + (x - lp);
    }

    inline float processHighShelf (float x, float fc, float gainDb, float fs) noexcept
    {
        if (std::abs (gainDb) < 0.01f)
            return x;
        constexpr float kPi = 3.14159265358979323846f;
        const float G = std::pow (10.0f, gainDb * 0.05f);
        const float sqG = std::sqrt (G);
        const float fcEff = std::min (std::max (fc / sqG, 20.0f), fs * 0.45f);
        const float g = std::tan (kPi * fcEff / fs);
        const float v = (x - z) * (g / (1.0f + g));
        const float lp = v + z;
        z = lp + v;
        return lp + G * (x - lp);
    }

private:
    float z = 0.0f;
};

// =============================================================================
// 1. SELECTABLE PREAMP & MAGNETIC-FLUX TRANSFORMER STAGE (V376 / HELIOS 69 / 1073)
// =============================================================================
class StripPreampStage
{
public:
    static constexpr int kPreV376   = 0; // Telefunken/TAB V376 (Haufe Iron + 24V Class-A)
    static constexpr int kPreHelios = 1; // Helios Type 69 (Lustraphone +20dB + 2128 Discrete)
    static constexpr int kPre1073   = 2; // Neve 1073 (T1454 + BA283 + Gapped M6 LO1166)

    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        reset();
    }

    void reset() noexcept
    {
        inDcHp.reset();
        fluxLp.reset();
        fluxDcHp.reset();
        voicePeak.reset();
        voiceLowShelf.reset();
        topLp.reset();
        outDcHp.reset();
    }

    // Small-signal unity-preserving asymmetric saturation (exact derivative = 1.0 at x = 0!)
    static inline float asymSat (float x, float ceilPos, float ceilNeg) noexcept
    {
        if (x >= 0.0f)
            return ceilPos * std::tanh (x / ceilPos);
        const float u = x / ceilNeg;
        return ceilNeg * (u / std::sqrt (1.0f + u * u));
    }

    // driveDb: 0..24 dB, trimGain: linear pre-trim, autoGain: compensates drive so EQ/Comp stay calibrated!
    inline float process (float x, int preModel, float driveDb, float trimGain, bool autoGain) noexcept
    {
        const int model = std::clamp (preModel, 0, 2);
        const float driveLin = std::pow (10.0f, std::clamp (driveDb, 0.0f, 24.0f) * 0.05f);

        float sig = inDcHp.processHP (x * driveLin, 9.0f, fs);

        if (model == kPreV376)
        {
            // Telefunken V376: High-headroom Haufe balanced input/output iron + ultra-linear 24V Class-A.
            // Minimal LF flux saturation until pushed hard; wide, crisp, tight German broadcast authority!
            const float lf = fluxLp.processLP (sig, 115.0f, fs);
            const float hf = sig - lf;
            const float lfSat = 1.85f * std::tanh (lf / 1.85f);
            float y = lfSat + hf;

            // Clean 24V Class-A output ceiling (very subtle 3rd + tiny 2nd only at high drive)
            y = asymSat (y, 2.35f, 2.55f);
            y = voiceLowShelf.processLowShelf (y, 85.0f, 0.25f, fs); // Subtle Haufe solid foundation
            y = topLp.processLP (y, 28000.0f, fs);                   // Wide-open broadcast bandwidth
            sig = outDcHp.processHP (y, 10.0f, fs);
        }
        else if (model == kPreHelios)
        {
            // Helios Type 69: Lustraphone +20 dB step-up into 2128 discrete amp.
            // Lively upper-mid rock push, earlier punchy grit & harmonic bite when driven!
            const float lf = fluxLp.processLP (sig, 145.0f, fs);
            const float hf = sig - lf;
            // Lustraphone core saturates earlier on lows & adds slight asymmetric step-up push
            const float lfSat = asymSat (lf, 1.05f, 1.28f);
            float y = lfSat + hf;

            // 2128 discrete transistor grind (slightly stiffer positive clip -> classic rock bark!)
            const float midBark = voicePeak.processPeak (y, 2350.0f, 0.72f, 0.75f, fs);
            y = asymSat (midBark, 1.12f, 1.36f);
            y = topLp.processLP (y, 25000.0f, fs); // Open top, zero blanket!
            sig = outDcHp.processHP (y, 12.0f, fs);
        }
        else // kPre1073
        {
            // Neve 1073: Marinair T1454 Mu-metal input + BA283 Class-A + DC-biased gapped M6 SiFe LO1166 output.
            // Strong frequency-dependent LF magnetic flux + asymmetric DC-premagnetized H2 bloom + warm low-mids!
            // 1. T1454 input iron (soft symmetric Mu-metal kiss)
            float y = 1.65f * std::tanh (sig / 1.65f);

            // 2. LO1166 gapped SiFe output transformer carrying ~85 mA Class-A DC current:
            //    Asymmetric flux curve (strong 2nd harmonic) concentrated in lows/low-mids!
            const float lf = fluxLp.processLP (y, 175.0f, fs);
            const float hf = y - lf;

            // DC magnetic offset inside the gapped steel core (removed cleanly by AC coupling afterward)
            constexpr float kDcFluxBias = 0.24f;
            const float zeroRef = asymSat (kDcFluxBias, 1.15f, 1.75f);
            const float lfSat = asymSat (lf + kDcFluxBias, 1.15f, 1.75f) - zeroRef;
            // Derivative at 0 for asymSat(x + 0.24, 1.15, 1.75) is sech^2(0.24/1.15) ~= 0.957 -> normalize unity!
            const float lfNorm = lfSat * 1.045f;
            y = fluxDcHp.processHP (lfNorm, 16.0f, fs) + hf;

            // BA283 Single-Ended Class-A stage (subtle operating bias -> warm H2 bloom across mids too!)
            constexpr float kBaBias = 0.18f;
            const float baZero = asymSat (kBaBias, 1.32f, 1.88f);
            y = (asymSat (y + kBaBias, 1.32f, 1.88f) - baZero) * 1.019f;
            y = voiceLowShelf.processLowShelf (y, 210.0f, 0.55f, fs);
            y = topLp.processLP (y, 21500.0f, fs);
            sig = outDcHp.processHP (y, 11.0f, fs);
        }

        // Smart Auto-Gain Compensation: tracks drive smoothly while preserving natural compression loudness feel
        const float comp = autoGain ? (1.0f / std::pow (driveLin, 0.88f)) : 1.0f;
        return sig * comp * trimGain;
    }

private:
    float fs = 88200.0f;
    StripOnePoleF   inDcHp, fluxLp, fluxDcHp, topLp, outDcHp;
    StripSVF        voicePeak;
    StripShelf1Pole voiceLowShelf;
};

// =============================================================================
// 2. CONTINUOUS HELIOS TYPE 69 PASSIVE INDUCTOR EQ (ZERO CHOKE POINTS!)
// =============================================================================
class StripHelios69EQ
{
public:
    static constexpr std::array<float, 4> kHpfFreqs  = { 0.0f, 45.0f, 80.0f, 110.0f };
    static constexpr std::array<float, 4> kBassFreqs = { 60.0f, 120.0f, 250.0f, 400.0f };
    static constexpr std::array<float, 7> kMidFreqs  = { 700.0f, 1000.0f, 1400.0f, 2800.0f, 3500.0f, 4500.0f, 6000.0f };

    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        reset();
    }

    void reset() noexcept
    {
        hpf.reset();
        bassEq.reset();
        midEq.reset();
        midInductorBp.reset();
        trebleShelf.reset();
    }

    inline float process (float x,
                          int hpfIdx,
                          int bassFreqIdx, float bassDb,
                          int midFreqIdx,  float midDb,
                          float trebDb) noexcept
    {
        float y = x;

        // 1. 2nd-Order Butterworth HPF (OFF / 45 / 80 / 110 Hz)
        const int hi = std::clamp (hpfIdx, 0, 3);
        if (hi > 0)
            y = hpf.processHP2 (y, kHpfFreqs[static_cast<size_t> (hi)], fs);

        // 2. Helios Continuous BASS (60 / 120 / 250 / 400 Hz, -15..+15 dB, proportional Q)
        //    At 0 dB = bit-exact bypass! Boosts are punchy inductor-bell; cuts are slightly wider & clean.
        if (std::abs (bassDb) >= 0.01f)
        {
            const float fc = kBassFreqs[static_cast<size_t> (std::clamp (bassFreqIdx, 0, 3))];
            const float absB = std::abs (bassDb);
            const float q = (bassDb > 0.0f) ? (0.68f + 0.042f * absB)   // Musical Helios LF bump
                                            : (0.62f + 0.025f * absB);  // Smooth low cut
            y = bassEq.processPeak (y, fc, q, bassDb, fs);
        }

        // 3. Helios Continuous MID (0.7 / 1.0 / 1.4 / 2.8 / 3.5 / 4.5 / 6.0 kHz, -15..+15 dB)
        //    Authentic Helios Peak/Trough behavior + Passive Inductor Core Saturation on Boosts!
        if (std::abs (midDb) >= 0.01f)
        {
            const float fc = kMidFreqs[static_cast<size_t> (std::clamp (midFreqIdx, 0, 6))];
            const float absM = std::abs (midDb);
            // Peak (boost) narrows gracefully as you push it; Trough (cut) stays slightly broader & smooth
            const float q = (midDb > 0.0f) ? (0.72f + 0.055f * absM)
                                           : (0.60f + 0.032f * absM);
            const float boosted = midEq.processPeak (y, fc, q, midDb, fs);

            if (midDb > 1.0f)
            {
                // Passive LC inductor core saturation ONLY on the resonant boosted energy:
                // Rounds off brittle spikes when boosting +6..+12 dB at 1.4k-4.5k on electric guitars!
                const float delta = boosted - y;
                const float indCeil = 1.15f;
                const float satDelta = indCeil * std::tanh (delta / indCeil);
                y = y + satDelta;
            }
            else
            {
                y = boosted;
            }
        }

        // 4. Helios 10 kHz Continuous High Shelf (-15..+15 dB, zero Nyquist cramping!)
        if (std::abs (trebDb) >= 0.01f)
            y = trebleShelf.processHighShelf (y, 10000.0f, trebDb, fs);

        return y;
    }

private:
    float fs = 88200.0f;
    StripSVF hpf;
    StripSVF bassEq;
    StripSVF midEq;
    StripSVF midInductorBp;
    StripSVF trebleShelf;
};

// =============================================================================
// 3. STEREO-LINKED DUAL-TOPOLOGY DYNAMICS SLOT (LA-3A / GREEN 436B VARI-MU)
// =============================================================================
class StripDynamicsBlock
{
public:
    static constexpr int kModeLA3A  = 0; // UREI LA-3A (T4B Dual-Release Opto + 1176 Class-AB + B11148 Iron)
    static constexpr int kModeGreen = 1; // Green Box Vari-Mu (Altec 436B / RS124 6BC8 Tube Limiting Amp)

    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        // LA-3A T4B optical cell time constants (faster T4B selected for LA-3A guitars)
        t4bAtkFast = 1.0f - std::exp (-1.0f / (0.0085f * fs)); // ~8.5 ms optical attack
        t4bRelFast = 1.0f - std::exp (-1.0f / (0.095f  * fs)); // ~95 ms fast initial recovery
        t4bMemAtk  = 1.0f - std::exp (-1.0f / (0.180f  * fs)); // Optical phosphor memory charge
        t4bMemRel  = 1.0f - std::exp (-1.0f / (1.850f  * fs)); // Long syrupy tail after sustained GR

        // Green Vari-Mu 6BC8 bias capacitor attack constants
        vmAtkStd  = 1.0f - std::exp (-1.0f / (0.016f * fs));   // 16 ms punchy RS124/436B attack
        vmAtkFast = 1.0f - std::exp (-1.0f / (0.004f * fs));   // 4 ms modded fast limiting clamp
        reset();
    }

    void reset() noexcept
    {
        t4bFastEnv = 0.0f;
        t4bMemEnv  = 0.0f;
        vmBiasEnv  = 0.0f;
        lastGrDb   = 0.0f;
        fbSample.fill (0.0f);
        for (int ch = 0; ch < 2; ++ch)
        {
            scHfBp[static_cast<size_t> (ch)].reset();
            scVmHp[static_cast<size_t> (ch)].reset();
            outFluxLp[static_cast<size_t> (ch)].reset();
            outTopLp[static_cast<size_t> (ch)].reset();
            outDcHp[static_cast<size_t> (ch)].reset();
            outVoicePeak[static_cast<size_t> (ch)].reset();
        }
    }

    // Processes 1 or 2 channels synchronously with true STEREO-LINKED detection and phase-coherent parallel MIX!
    //   peakRed01 : 0..1 (0 = off / no GR, 1 = deep compression / limiting)
    //   makeupLin : linear makeup gain
    //   ctrl3_01  : In LA-3A = HF Contour (0..1); In GREEN = Recovery/Release speed (0 = fast 120ms, 1 = slow 2.0s)
    //   altSwitch : In LA-3A = LIMIT (true) vs COMP (false); In GREEN = FAST ATK (true) vs STD ATK (false)
    //   mix01     : 0..1 parallel dry/wet blend
    inline void processStereoSample (float* chSamples,
                                     int numChannels,
                                     int compMode,
                                     float peakRed01,
                                     float makeupLin,
                                     float ctrl3_01,
                                     bool altSwitch,
                                     float mix01) noexcept
    {
        const int nCh = std::clamp (numChannels, 1, 2);
        const float dry0 = chSamples[0];
        const float dry1 = (nCh > 1) ? chSamples[1] : dry0;

        float grLinear = 1.0f;

        if (compMode == kModeLA3A)
        {
            // === UREI LA-3A: Feedback T4B Optical Cell ===
            // Sidechain senses feedback output (fbSample) with optional HF Contour emphasis (~3.8 kHz)
            const float hfAmt = std::clamp (ctrl3_01, 0.0f, 1.0f) * 2.2f;
            float detPeak = 0.0f;
            for (int c = 0; c < nCh; ++c)
            {
                const auto idx = static_cast<size_t> (c);
                const float fb = fbSample[idx];
                const float hfComp = (hfAmt > 0.01f) ? scHfBp[idx].processBP (fb, 3800.0f, 0.75f, fs) : 0.0f;
                const float sc = fb + hfAmt * hfComp;
                detPeak = std::max (detPeak, std::abs (sc));
            }

            // Peak Reduction drives the T4B electroluminescent panel (0 = dark panel -> 0.0 dB GR!)
            const float pr = std::clamp (peakRed01, 0.0f, 1.0f);
            const float panelDrive = std::pow (pr, 1.45f) * 28.0f;
            const float elThresh = 0.028f;
            const float elExcite = std::max (0.0f, detPeak * panelDrive - elThresh);

            // Authentic dual-stage T4B optical cell release (fast initial drop + phosphor memory tail!)
            const float fastCoeff = (elExcite > t4bFastEnv) ? t4bAtkFast : t4bRelFast;
            t4bFastEnv += fastCoeff * (elExcite - t4bFastEnv);

            const float memCoeff = (t4bFastEnv > t4bMemEnv) ? t4bMemAtk : t4bMemRel;
            t4bMemEnv += memCoeff * (t4bFastEnv - t4bMemEnv);

            const float t4bCell = 0.68f * t4bFastEnv + 0.32f * t4bMemEnv;

            // COMP (~3.5:1 soft optical curve) vs LIMIT (~12:1 steeper optical clamp)
            const float slope = altSwitch ? 1.85f : 0.92f;
            const float atten = 1.0f / (1.0f + slope * std::pow (t4bCell, altSwitch ? 1.18f : 0.92f));
            grLinear = std::clamp (atten, 0.08f, 1.0f); // Up to ~22 dB max GR

            // Apply optical attenuation + 1176 Rev F/G Class-AB stage + B11148 output transformer mid-push!
            for (int c = 0; c < nCh; ++c)
            {
                const auto idx = static_cast<size_t> (c);
                const float dry = (c == 0) ? dry0 : dry1;

                const float compressed = dry * grLinear;
                // Update feedback node BEFORE makeup/mix (authentic LA-3A sidechain tap after fixed amp)
                fbSample[idx] = compressed;

                float wet = compressed * makeupLin;

                // Subtle B11148 iron & Class-AB punch (calibrated for ZERO treble choke & unity at clean!)
                const float lf = outFluxLp[idx].processLP (wet, 130.0f, fs);
                const float hf = wet - lf;
                wet = 1.90f * std::tanh (lf / 1.90f) + hf;
                wet = 2.15f * std::tanh (wet / 2.15f);
                // Iconic LA-3A subtle forward upper-mid focus (+0.45 dB @ 1.9 kHz, wide-open 22 kHz top!)
                wet = outVoicePeak[idx].processPeak (wet, 1900.0f, 0.75f, 0.45f, fs);
                wet = outTopLp[idx].processLP (outDcHp[idx].processHP (wet, 10.0f, fs), 25000.0f, fs);

                chSamples[c] = dry * (1.0f - mix01) + wet * mix01;
            }
        }
        else
        {
            // === GREEN VARI-MU (Altec 436B / Abbey Road RS124 Limiting Amp) ===
            // Feedforward-assisted feedback vari-mu detector with 90 Hz sidechain HPF (no muddy bass pumping!)
            float detPeak = 0.0f;
            for (int c = 0; c < nCh; ++c)
            {
                const auto idx = static_cast<size_t> (c);
                const float dry = (c == 0) ? dry0 : dry1;
                // Hybrid feedback/feedforward sense for authentic limiting amp clamp on fast guitar spikes
                const float senseSig = 0.65f * fbSample[idx] + 0.35f * dry;
                const float scHp = scVmHp[idx].processHP (senseSig, 90.0f, fs);
                detPeak = std::max (detPeak, std::abs (scHp));
            }

            const float pr = std::clamp (peakRed01, 0.0f, 1.0f);
            const float vmDrive = std::pow (pr, 1.40f) * 16.0f;
            const float vmExcite = std::max (0.0f, detPeak * vmDrive - 0.025f);

            // Recovery knob (0..1): 120 ms (fast punchy RS124 pos 1) -> 2.0 s (syrupy Beatles hold pos 6)
            const float recSec = 0.12f * std::pow (16.5f, std::clamp (ctrl3_01, 0.0f, 1.0f));
            const float vmRel = 1.0f - std::exp (-1.0f / (recSec * fs));
            const float vmAtk = altSwitch ? vmAtkFast : vmAtkStd;

            vmBiasEnv += ((vmExcite > vmBiasEnv) ? vmAtk : vmRel) * (vmExcite - vmBiasEnv);

            // Authentic 6BC8 Remote-Cutoff Vari-Mu Curve:
            //   Gentle 1.8:1-3:1 glue at light GR, tightening progressively into 12:1-18:1 limiting when pushed!
            const float gmReduction = std::exp (-1.05f * std::pow (vmBiasEnv, 0.88f));
            grLinear = std::clamp (gmReduction, 0.07f, 1.0f); // Up to ~23 dB limiting

            for (int c = 0; c < nCh; ++c)
            {
                const auto idx = static_cast<size_t> (c);
                const float dry = (c == 0) ? dry0 : dry1;

                // 6BC8 push-pull vari-mu tube saturation tightens gently as grid bias deepens (warm tube glue!)
                const float biased = dry * grLinear;
                const float grDepth = 1.0f - grLinear; // 0 at no GR -> ~0.85 at heavy limiting
                const float tubeCeil = 2.20f - 1.45f * grDepth;
                const float vmBias = 0.08f * grDepth;
                const float vmZero = tubeCeil * std::tanh (vmBias / tubeCeil);
                const float vmTube = tubeCeil * std::tanh ((biased + vmBias) / tubeCeil) - vmZero;
                fbSample[idx] = vmTube;

                float wet = vmTube * makeupLin;

                // Vintage 436B/RS124 output iron: warm 260 Hz roundness + gentle silky >16 kHz roll (zero mud!)
                const float lf = outFluxLp[idx].processLP (wet, 155.0f, fs);
                const float hf = wet - lf;
                wet = 1.65f * std::tanh (lf / 1.65f) + hf;
                wet = outVoicePeak[idx].processPeak (wet, 260.0f, 0.70f, 0.45f, fs);
                wet = outTopLp[idx].processLP (outDcHp[idx].processHP (wet, 11.0f, fs), 21000.0f, fs);

                chSamples[c] = dry * (1.0f - mix01) + wet * mix01;
            }
        }

        lastGrDb = 20.0f * std::log10 (std::max (grLinear, 1.0e-4f)); // Negative dB (0.0 down to -23.0 dB)
    }

    inline float getLastGrDb() const noexcept { return lastGrDb; }

private:
    float fs = 88200.0f;
    float t4bAtkFast = 0.001f, t4bRelFast = 0.0001f;
    float t4bMemAtk  = 0.0001f, t4bMemRel = 0.00001f;
    float vmAtkStd   = 0.001f, vmAtkFast  = 0.003f;

    float t4bFastEnv = 0.0f;
    float t4bMemEnv  = 0.0f;
    float vmBiasEnv  = 0.0f;
    float lastGrDb   = 0.0f;

    std::array<float, 2> fbSample {};
    std::array<StripSVF, 2>      scHfBp;
    std::array<StripOnePoleF, 2> scVmHp;
    std::array<StripOnePoleF, 2> outFluxLp;
    std::array<StripOnePoleF, 2> outTopLp;
    std::array<StripOnePoleF, 2> outDcHp;
    std::array<StripSVF, 2>      outVoicePeak;
};

struct StripEngine
{
    std::array<StripPreampStage, 2> pre;
    std::array<StripHelios69EQ, 2>  eq;
    StripDynamicsBlock              dyn;

    void prepare (double sampleRate) noexcept
    {
        for (int c = 0; c < 2; ++c)
        {
            pre[static_cast<size_t> (c)].prepare (sampleRate);
            eq[static_cast<size_t> (c)].prepare (sampleRate);
        }
        dyn.prepare (sampleRate);
    }

    void reset() noexcept
    {
        for (int c = 0; c < 2; ++c)
        {
            pre[static_cast<size_t> (c)].reset();
            eq[static_cast<size_t> (c)].reset();
        }
        dyn.reset();
    }
};
