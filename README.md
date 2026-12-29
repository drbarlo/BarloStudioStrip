# Dr. Barlo Studio Strip 69 v1.0 (Windows 64-bit VST3)

Kabin simulasyonu (**Barlo Reactive 212 v1.1** vb.) arkasina takilmak uzere tasarlanmis, tamamen beyaz-kutu algoritmik **PREAMP & TRAFO -> HELIOS 69 SUREKLI BOBINLI EQ -> LA-3A / GREEN VARI-MU** analog kanal seridi VST3 eklentisi.

## Mimari & Ozellikler
- **Sinyal Akisi:** `IN -> [FAZ] -> [PREAMP & TRAFO] -> [HELIOS 69 EQ] -> [LA-3A / GREEN VARI-MU] -> [OUT FADER]`
- **1. Secmeli Vintage Preamfi & Manyetik Aki Trafosu (`PRE IN/OUT`):**
  - `V376` (Telefunken/TAB V376, `Haufe` Demirleri + `24V` Class-A): Yuksek headroom, genis bant, siki bas ve Alman yayin netligi.
  - `HELIOS 69` (`Lustraphone` Step-Up + `2128` Ayrik Kat): Orta-frekans odakli rock hırıltisi ve canli ust-orta isirigi.
  - `NEVE 1073` (`T1454` + `BA283` Class-A + DC-Biasli `M6 LO1166`): Guclu asimetrik 2. harmonik, alt-frekans manyetik aki govdesi ve ipeksi ust bant.
  - `INPUT DRIVE (0..+24 dB)` + **`AUTO-GAIN`** + **`PRE TRIM (-12..+12 dB)`**.
- **2. Surekli Helios Type 69 Bobinli EQ (`EQ IN/OUT`):**
  - `HPF`: `OFF / 45 / 80 / 110 Hz` (2. derece Butterworth).
  - `BASS`: `60 / 120 / 250 / 400 Hz` surekli `-15..+15 dB` boost/cut.
  - `MID`: `0.7 / 1.0 / 1.4 / 2.8 / 3.5 / 4.5 / 6.0 kHz` surekli `-15..+15 dB` (`Peak/Trough` orantili Q + boost'ta pasif bobin doygunlugu).
  - `TREBLE`: `10 kHz` surekli `-15..+15 dB` ust raf.
- **3. Stereo-Linked Tek Dinamik Slotu (`DYN IN/OUT` + Paralel `MIX` + Igneli VU Metre):**
  - `LA-3A`: Gercek geri beslemeli `T4B` cift asama release + `HF Contour` sidechain + `COMP/LIMIT` + `B11148` cikis trafosu.
  - `GREEN VARI-MU` (`Altec 436B / RS124` Limiting Amp): `6BC8` degisken egimli lamba sıkıstirma (`2:1` -> `15:1`), `STD/FAST` atak, surekli `RECOVERY` (`120 ms..2.0 s`), `90 Hz` sidechain HPF.
  - **`GR / OUT / IN`** secmeli aydinlatmali analog igneli VU metre, faz cevirici, `OS: 2x / 4x / 8x` + `AUTO 8x MIXDOWN`.
