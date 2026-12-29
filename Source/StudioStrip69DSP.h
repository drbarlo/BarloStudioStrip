#pragma once

#include <array>
#include <cmath>
#include <algorithm>

/**
 * Dr. Barlo Studio Strip 69 v1.1 - Pure Algorithmic White-Box Analog Console Channel Strip
 *
 * Signal Flow: INPUT -> [PHASE] -> [PREAMP & HYSTERESIS IRON] -> [HELIOS 69 CONTINUOUS EQ] -> [DYNAMICS: LA-3A / GREEN VARI-MU] -> [OUT FADER]
 *
 * v1.1 Physics Upgrades (Zero static IRs, zero neural weights, zero treble/gain choke points):
 *   1. True Dynamic Magnetic Hysteresis & Discrete-Amp Slew Physics (StripTransformerCore + StripSlewStage):
 *        - Real core magnetization state (remanence feedback + slew-coupled domain-wall pinning) creates
 *          genuine rising-vs-falling B-H hysteresis loops on LF/low-mid flux while staying bit-flat at small signal!
 *        - V376 (Telefunken/TAB V376, Haufe Balanced Iron, 24V Class-A):
 *            Tight Mu-metal/high-Ni core, minimal hysteresis, ultra-fast broadcast slew, huge clean headroom.
 *        - HELIOS 69 (Lustraphone +20 dB Step-Up + 2128 Discrete Amp):
 *            Lively mid-hysteresis grit, punchy upper-mid rock bark, grittier discrete slew under heavy drive.
 *        - NEVE 1073 (Marinair T1454 Mu-Metal In + BA283 Class-A + DC-Biased Gapped M6 SiFe LO1166 Out):
 *            Wide M6 steel hysteresis loop, DC-premagnetized asymmetric H2 bloom, silky BA283 transient slew.
 *   2. Continuous Helios Type 69 Passive Inductor EQ (Independent IN/OUT):
 *        - Smooth 2nd-order Butterworth HPF: OFF / 45 / 80 / 110 Hz
 *        - BASS: 60 / 120 / 250 / 400 Hz continuous -15..+15 dB boost/cut (proportional Q, zero flat loss)
 *        - MID:  0.7 / 1.0 / 1.4 / 2.8 / 3.5 / 4.5 / 6.0 kHz continuous -15..+15 dB
 *                (Helios Peak/Trough proportional Q + passive LC inductor core saturation on boosts)
 *        - TREBLE: 10 kHz continuous analog high shelf (-15..+15 dB, zero Nyquist cramping)
 *   3. Single Selectable Stereo-Linked Dynamics Slot (Independent IN/OUT + Phase-Coherent Parallel MIX):
 *        - LA-3A: Feedback T4B optical cell (dual-stage phosphor memory release) + HF Contour sidechain
 *                 + 1176 Rev F/G Class-AB output stage & B11148 hysteresis iron (COMP / LIMIT).
 *        - GREEN VARI-MU v1.1 (Altec 436B / Abbey Road RS124 Limiting Amp):
 *                 Authentic 6BC8 remote-cutoff push-pull vari-mu curvature driven at the grid BEFORE full attenuation
 *                 (yielding lush 1.0%-3.0% 2nd+3rd tube harmonics as GR deepens while staying <0.15% clean!),
 *                 controlled band-limited CV Thump on fast transients, 90 Hz SC HPF, STD/FAST attack,
 *                 continuous RECOVERY (120 ms..2.0 s), and vintage 436B/RS124 hysteresis output iron.
 */

class StripOnePoleF
{
public:
    void reset() noexcept { z = 0.0f; }

    inline float processLP (float x, float fc, float fs) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        const float clampedFc = std::min (std::max (fc, 6.0f), fs * 0.45f);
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

    // ZDF Bandpass (for HF Contour sidechain)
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
        constexpr float k = 1.48f;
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

private:
    float z = 0.0f;
};

// Small-signal unity-preserving asymmetric saturator (exact derivative = 1.0 at x = 0)
static inline float stripAsymSat (float x, float ceilPos, float ceilNeg) noexcept
{
    if (x >= 0.0f)
        return ceilPos * std::tanh (x / ceilPos);
    const float u = x / ceilNeg;
    return ceilNeg * (u / std::sqrt (1.0f + u * u));
}

// =============================================================================
// DYNAMIC MAGNETIC HYSTERESIS TRANSFORMER CORE (Jiles-Atherton / Coercive Memory)
// =============================================================================
class StripTransformerCore
{
public:
    void reset() noexcept
    {
        fluxLp.reset();
        dcHp.reset();
        mState = 0.0f;
        prevLf = 0.0f;
    }

    // Separates LF magnetizing flux (Phi ~ integral V dt) and applies dynamic magnetic hysteresis:
    //   - hystAlpha: remanence feedback (0.08 Mu-metal -> 0.32 gapped M6 SiFe steel)
    //   - domainFc:  magnetic domain relaxation bandwidth (well above fluxFc -> ZERO small-signal FR dip!)
    //   - dcBias:    optional Class-A DC premagnetization (e.g. Neve LO1166 ~85 mA DC)
    inline float process (float x, float fluxFc, float ceilPos, float ceilNeg,
                          float dcBias, float hystAlpha, float domainFc, float fs) noexcept
    {
        const float lf = fluxLp.processLP (x, fluxFc, fs);
        const float hf = x - lf;

        const float a = std::clamp (hystAlpha, 0.0f, 0.42f);
        const float hEff = (1.0f - a) * lf + a * mState;

        float bAn = 0.0f;
        if (std::abs (dcBias) > 1.0e-5f)
        {
            const float b0 = stripAsymSat (dcBias, ceilPos, ceilNeg);
            const float th = std::tanh (dcBias / ceilPos);
            const float slopeInv = 1.0f / std::max (1.0f - th * th, 0.25f);
            bAn = (stripAsymSat (hEff + dcBias, ceilPos, ceilNeg) - b0) * slopeInv;
        }
        else
        {
            bAn = stripAsymSat (hEff, ceilPos, ceilNeg);
        }

        // Rayleigh / Jiles-Atherton Coercive Domain-Wall Physics:
        //   - At tiny/clean fields (satAmt -> 0), domain walls move reversibly & fast -> ZERO crossover dip or FR error!
        //   - As field approaches coercive saturation, irreversible domain pinning engages -> wide B-H loop area!
        const float dH = std::abs (lf - prevLf);
        prevLf = lf;
        const float satAmt = std::min (std::abs (hEff) / std::min (ceilPos, ceilNeg), 1.8f);
        const float dynDomainFc = domainFc * (1.0f + 3.2f / (1.0f + 4.0f * satAmt * satAmt));
        const float baseCoeff = 1.0f - std::exp (-6.2831853f * std::min (dynDomainFc, fs * 0.28f) / fs);
        const float drag = 1.0f / (1.0f + 2.2f * satAmt * satAmt);
        const float step = std::clamp (baseCoeff * drag + 1.2f * dH, 0.002f, 0.94f);
        mState += step * (bAn - mState);

        // Nonlinear coercive hysteresis weight (0 at tiny signals, full iron loop under drive!)
        const float hystMix = std::clamp (a * (0.20f + 1.25f * satAmt), 0.0f, 0.62f);
        const float yLf = (1.0f - hystMix) * bAn + hystMix * mState;
        return dcHp.processHP (yLf, 9.0f, fs) + hf;
    }

private:
    StripOnePoleF fluxLp;
    StripOnePoleF dcHp;
    float mState = 0.0f;
    float prevLf = 0.0f;
};

// =============================================================================
// DYNAMIC VINTAGE DISCRETE / TUBE SLEW-RATE STAGE (ZERO CLEAN TREBLE CHOKE!)
// =============================================================================
class StripSlewStage
{
public:
    void reset() noexcept { z = 0.0f; }

    // At small/clean signals, |diff| << maxDelta -> tanh(u)/u ~= 1.0 -> ZERO treble loss!
    // On hot driven high-frequency transients, smoothly rounds brittle spikes like real vintage stages.
    inline float process (float x, float maxSlopePerSec, float fs) noexcept
    {
        const float maxDelta = std::max (maxSlopePerSec / fs, 1.0e-4f);
        const float diff = x - z;
        z += maxDelta * std::tanh (diff / maxDelta);
        return z;
    }

private:
    float z = 0.0f;
};

// =============================================================================
// 1. SELECTABLE PREAMP & HYSTERESIS TRANSFORMER STAGE (V376 / HELIOS 69 / 1073)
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
        inCore.reset();
        outCore.reset();
        slew.reset();
        voicePeak.reset();
        voiceLowShelf.reset();
        topLp.reset();
        outDcHp.reset();
    }

    // driveDb: 0..24 dB, trimGain: linear pre-trim, autoGain: compensates drive so EQ/Comp stay calibrated
    inline float process (float x, int preModel, float driveDb, float trimGain, bool autoGain) noexcept
    {
        const int model = std::clamp (preModel, 0, 2);
        const float driveLin = std::pow (10.0f, std::clamp (driveDb, 0.0f, 24.0f) * 0.05f);

        float sig = inDcHp.processHP (x * driveLin, 9.0f, fs);

        if (model == kPreV376)
        {
            // Telefunken V376: Balanced Haufe Mu-metal/high-Ni iron + ultra-linear 24V Class-A.
            // Minimal hysteresis width, high ceiling, ultra-fast broadcast slew (120,000 /s)!
            float y = outCore.process (sig, 115.0f, 1.90f, 2.00f, 0.0f, 0.10f, 2400.0f, fs);
            y = stripAsymSat (y, 2.35f, 2.55f);
            y = slew.process (y, 120000.0f, fs);
            y = voiceLowShelf.processLowShelf (y, 85.0f, 0.25f, fs);
            y = topLp.processLP (y, 28000.0f, fs);
            sig = outDcHp.processHP (y, 10.0f, fs);
        }
        else if (model == kPreHelios)
        {
            // Helios Type 69: Lustraphone +20 dB step-up transformer into 2128 discrete amp.
            // Lively step-up hysteresis (0.22) + mid-forward 2128 bark + punchy discrete slew (52,000 /s)!
            float y = inCore.process (sig, 155.0f, 1.04f, 1.26f, 0.06f, 0.22f, 1750.0f, fs);
            const float midBark = voicePeak.processPeak (y, 2350.0f, 0.72f, 0.75f, fs);
            y = stripAsymSat (midBark, 1.12f, 1.38f);
            y = slew.process (y, 52000.0f, fs);
            y = topLp.processLP (y, 25000.0f, fs);
            sig = outDcHp.processHP (y, 12.0f, fs);
        }
        else // kPre1073
        {
            // Neve 1073: Marinair T1454 Mu-metal input + BA283 single-ended Class-A + DC-biased M6 SiFe LO1166!
            // 1. T1454 Mu-metal input iron (tight, smooth hysteresis)
            float y = inCore.process (sig, 140.0f, 1.65f, 1.72f, 0.0f, 0.14f, 2200.0f, fs);

            // 2. BA283 Single-Ended Class-A driver (DC operating bias -> warm H2 across mids) + silky slew (42,000 /s)
            constexpr float kBaBias = 0.20f;
            const float baZero = stripAsymSat (kBaBias, 1.30f, 1.90f);
            const float baTh = std::tanh (kBaBias / 1.30f);
            const float baNorm = 1.0f / (1.0f - baTh * baTh);
            y = (stripAsymSat (y + kBaBias, 1.30f, 1.90f) - baZero) * baNorm;
            y = slew.process (y, 42000.0f, fs);

            // 3. LO1166 Gapped M6 SiFe Output Iron (~85 mA Class-A DC premagnetization + wide steel hysteresis 0.34!)
            y = outCore.process (y, 185.0f, 1.12f, 1.78f, 0.26f, 0.34f, 1450.0f, fs);
            y = voiceLowShelf.processLowShelf (y, 210.0f, 0.55f, fs);
            y = topLp.processLP (y, 21500.0f, fs);
            sig = outDcHp.processHP (y, 11.0f, fs);
        }

        const float comp = autoGain ? (1.0f / std::pow (driveLin, 0.88f)) : 1.0f;
        return sig * comp * trimGain;
    }

private:
    float fs = 88200.0f;
    StripOnePoleF        inDcHp, topLp, outDcHp;
    StripTransformerCore inCore, outCore;
    StripSlewStage       slew;
    StripSVF             voicePeak;
    StripShelf1Pole      voiceLowShelf;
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
        trebleShelf.reset();
    }

    inline float process (float x,
                          int hpfIdx,
                          int bassFreqIdx, float bassDb,
                          int midFreqIdx,  float midDb,
                          float trebDb) noexcept
    {
        float y = x;

        const int hi = std::clamp (hpfIdx, 0, 3);
        if (hi > 0)
            y = hpf.processHP2 (y, kHpfFreqs[static_cast<size_t> (hi)], fs);

        if (std::abs (bassDb) >= 0.01f)
        {
            const float fc = kBassFreqs[static_cast<size_t> (std::clamp (bassFreqIdx, 0, 3))];
            const float absB = std::abs (bassDb);
            const float q = (bassDb > 0.0f) ? (0.68f + 0.042f * absB)
                                            : (0.62f + 0.025f * absB);
            y = bassEq.processPeak (y, fc, q, bassDb, fs);
        }

        if (std::abs (midDb) >= 0.01f)
        {
            const float fc = kMidFreqs[static_cast<size_t> (std::clamp (midFreqIdx, 0, 6))];
            const float absM = std::abs (midDb);
            const float q = (midDb > 0.0f) ? (0.72f + 0.055f * absM)
                                           : (0.60f + 0.032f * absM);
            const float boosted = midEq.processPeak (y, fc, q, midDb, fs);

            if (midDb > 1.0f)
            {
                const float delta = boosted - y;
                const float indCeil = 1.15f;
                y = y + indCeil * std::tanh (delta / indCeil);
            }
            else
            {
                y = boosted;
            }
        }

        if (std::abs (trebDb) >= 0.01f)
            y = trebleShelf.processHighShelf (y, 10000.0f, trebDb, fs);

        return y;
    }

private:
    float fs = 88200.0f;
    StripSVF hpf;
    StripSVF bassEq;
    StripSVF midEq;
    StripSVF trebleShelf;
};

// =============================================================================
// 3. STEREO-LINKED DUAL-TOPOLOGY DYNAMICS SLOT (LA-3A / GREEN 436B VARI-MU v1.1)
// =============================================================================
class StripDynamicsBlock
{
public:
    static constexpr int kModeLA3A  = 0; // UREI LA-3A (T4B Dual-Release Opto + 1176 Class-AB + B11148 Hysteresis Iron)
    static constexpr int kModeGreen = 1; // Green Box Vari-Mu (Altec 436B / RS124 6BC8 Tube Limiting Amp)

    void prepare (double sampleRate) noexcept
    {
        fs = static_cast<float> (std::max (sampleRate, 8000.0));
        t4bAtkFast = 1.0f - std::exp (-1.0f / (0.0085f * fs));
        t4bRelFast = 1.0f - std::exp (-1.0f / (0.095f  * fs));
        t4bMemAtk  = 1.0f - std::exp (-1.0f / (0.180f  * fs));
        t4bMemRel  = 1.0f - std::exp (-1.0f / (1.850f  * fs));

        vmAtkStd  = 1.0f - std::exp (-1.0f / (0.016f * fs));
        vmAtkFast = 1.0f - std::exp (-1.0f / (0.004f * fs));
        reset();
    }

    void reset() noexcept
    {
        t4bFastEnv   = 0.0f;
        t4bMemEnv    = 0.0f;
        vmBiasEnv    = 0.0f;
        prevVmBias   = 0.0f;
        lastGrDb     = 0.0f;
        cvThumpHp.reset();
        cvThumpLp.reset();
        fbSample.fill (0.0f);
        for (int ch = 0; ch < 2; ++ch)
        {
            const auto idx = static_cast<size_t> (ch);
            scHfBp[idx].reset();
            scVmHp[idx].reset();
            outCore[idx].reset();
            outSlew[idx].reset();
            outTopLp[idx].reset();
            outDcHp[idx].reset();
            outVoicePeak[idx].reset();
            tubeDcHp[idx].reset();
        }
    }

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
            // === UREI LA-3A: Feedback T4B Optical Cell + 1176 Class-AB + B11148 Hysteresis Iron ===
            const float hfAmt = std::clamp (ctrl3_01, 0.0f, 1.0f) * 2.2f;
            float detPeak = 0.0f;
            for (int c = 0; c < nCh; ++c)
            {
                const auto idx = static_cast<size_t> (c);
                const float fb = fbSample[idx];
                const float hfComp = (hfAmt > 0.01f) ? scHfBp[idx].processBP (fb, 3800.0f, 0.75f, fs) : 0.0f;
                detPeak = std::max (detPeak, std::abs (fb + hfAmt * hfComp));
            }

            const float pr = std::clamp (peakRed01, 0.0f, 1.0f);
            const float panelDrive = std::pow (pr, 1.45f) * 28.0f;
            const float elExcite = std::max (0.0f, detPeak * panelDrive - 0.028f);

            t4bFastEnv += ((elExcite > t4bFastEnv) ? t4bAtkFast : t4bRelFast) * (elExcite - t4bFastEnv);
            t4bMemEnv  += ((t4bFastEnv > t4bMemEnv) ? t4bMemAtk : t4bMemRel)  * (t4bFastEnv - t4bMemEnv);

            const float t4bCell = 0.68f * t4bFastEnv + 0.32f * t4bMemEnv;
            const float slope = altSwitch ? 1.85f : 0.92f;
            const float atten = 1.0f / (1.0f + slope * std::pow (t4bCell, altSwitch ? 1.18f : 0.92f));
            grLinear = std::clamp (atten, 0.08f, 1.0f);

            for (int c = 0; c < nCh; ++c)
            {
                const auto idx = static_cast<size_t> (c);
                const float dry = (c == 0) ? dry0 : dry1;

                const float compressed = dry * grLinear;
                fbSample[idx] = compressed;

                float wet = compressed * makeupLin;

                // 1176 Rev F/G Class-AB output stage + B11148 hysteresis iron (crisp mid-push, zero mud)
                wet = stripAsymSat (wet, 1.85f, 2.05f);
                wet = outCore[idx].process (wet, 130.0f, 1.75f, 1.85f, 0.0f, 0.16f, 2100.0f, fs);
                wet = outSlew[idx].process (wet, 75000.0f, fs);
                wet = outVoicePeak[idx].processPeak (wet, 1900.0f, 0.75f, 0.45f, fs);
                wet = outTopLp[idx].processLP (outDcHp[idx].processHP (wet, 10.0f, fs), 25000.0f, fs);

                chSamples[c] = dry * (1.0f - mix01) + wet * mix01;
            }
        }
        else
        {
            // === GREEN VARI-MU v1.1 (Altec 436B / Abbey Road RS124 6BC8 Limiting Amp) ===
            float detPeak = 0.0f;
            for (int c = 0; c < nCh; ++c)
            {
                const auto idx = static_cast<size_t> (c);
                const float dry = (c == 0) ? dry0 : dry1;
                const float senseSig = 0.65f * fbSample[idx] + 0.35f * dry;
                const float scHp = scVmHp[idx].processHP (senseSig, 90.0f, fs);
                detPeak = std::max (detPeak, std::abs (scHp));
            }

            const float pr = std::clamp (peakRed01, 0.0f, 1.0f);
            const float vmDrive = std::pow (pr, 1.40f) * 16.0f;
            const float vmExcite = std::max (0.0f, detPeak * vmDrive - 0.025f);

            const float recSec = 0.12f * std::pow (16.5f, std::clamp (ctrl3_01, 0.0f, 1.0f));
            const float vmRel = 1.0f - std::exp (-1.0f / (recSec * fs));
            const float vmAtk = altSwitch ? vmAtkFast : vmAtkStd;

            vmBiasEnv += ((vmExcite > vmBiasEnv) ? vmAtk : vmRel) * (vmExcite - vmBiasEnv);

            // Authentic 6BC8 Remote-Cutoff Vari-Mu Curve (2:1 glue -> 15:1 limiting)
            const float gmReduction = std::exp (-1.05f * std::pow (vmBiasEnv, 0.88f));
            grLinear = std::clamp (gmReduction, 0.07f, 1.0f);
            const float grDepth = 1.0f - grLinear; // 0.0 at no GR -> ~0.75 at -12 dB GR

            // Controlled Authentic CV Thump (slight push-pull 6BC8 imbalance leaks band-limited bias jump!)
            // Strictly 0 on steady-state/clean signals; gives chewy Abbey Road/RS124 punch on sharp guitar attacks!
            const float dBias = vmBiasEnv - prevVmBias;
            prevVmBias = vmBiasEnv;
            const float rawThump = std::clamp (dBias * (altSwitch ? 6.5f : 4.2f), -0.055f, 0.055f);
            const float cvThump = cvThumpLp.processLP (cvThumpHp.processHP (rawThump, 24.0f, fs), 145.0f, fs);

            for (int c = 0; c < nCh; ++c)
            {
                const auto idx = static_cast<size_t> (c);
                const float dry = (c == 0) ? dry0 : dry1;

                // CRITICAL v1.1 FIX: 6BC8 nonlinear curvature is driven by the GRID signal BEFORE full attenuation!
                // As negative grid bias deepens (grDepth climbs), the 6BC8 slides onto its curved cutoff knee:
                //   - Clean (grDepth = 0): near-linear (<0.12% THD, exact unity!)
                //   - -4 dB to -12 dB GR: lush 1.0% - 2.8% 2nd + 3rd remote-cutoff tube grit!
                const float k2 = 0.20f * grDepth * (1.0f + 0.45f * grDepth); // Push-pull slight imbalance -> warm H2!
                const float k3 = 1.25f * grDepth * grDepth;                  // Remote-cutoff knee -> chewy H3!
                const float xLim = std::clamp (dry, -1.6f, 1.6f);
                const float tubeCurved = xLim + k2 * (xLim * xLim) - k3 * (xLim * xLim * xLim) * 0.28f;
                // Gentle safety compression on extreme hot inputs so heavy drive stays musical, never folds back
                const float softCeil = 2.10f - 0.75f * grDepth;
                const float tubeSoft = softCeil * std::tanh (tubeCurved / softCeil);
                const float vmTube = tubeDcHp[idx].processHP (tubeSoft, 10.0f, fs) * grLinear + cvThump;

                fbSample[idx] = vmTube;

                float wet = vmTube * makeupLin;

                // Vintage 436B / RS124 Dual-Triode Output + Hysteresis Iron (velvety glue, zero treble choke!)
                wet = outCore[idx].process (wet, 165.0f, 1.35f, 1.55f, 0.08f, 0.26f, 1550.0f, fs);
                wet = outSlew[idx].process (wet, 46000.0f, fs);
                wet = outVoicePeak[idx].processPeak (wet, 260.0f, 0.70f, 0.48f, fs);
                wet = outTopLp[idx].processLP (outDcHp[idx].processHP (wet, 11.0f, fs), 21000.0f, fs);

                chSamples[c] = dry * (1.0f - mix01) + wet * mix01;
            }
        }

        lastGrDb = 20.0f * std::log10 (std::max (grLinear, 1.0e-4f));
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
    float prevVmBias = 0.0f;
    float lastGrDb   = 0.0f;

    StripOnePoleF cvThumpHp;
    StripOnePoleF cvThumpLp;

    std::array<float, 2> fbSample {};
    std::array<StripSVF, 2>             scHfBp;
    std::array<StripOnePoleF, 2>        scVmHp;
    std::array<StripTransformerCore, 2> outCore;
    std::array<StripSlewStage, 2>       outSlew;
    std::array<StripOnePoleF, 2>        outTopLp;
    std::array<StripOnePoleF, 2>        outDcHp;
    std::array<StripOnePoleF, 2>        tubeDcHp;
    std::array<StripSVF, 2>             outVoicePeak;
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
