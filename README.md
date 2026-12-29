# Dr. Barlo Studio Strip 69 v1.1 (Windows 64-bit VST3)

Kabin simulasyonu (**Barlo Reactive 212 v1.1** vb.) arkasina takilmak uzere tasarlanmis, tamamen beyaz-kutu algoritmik **PREAMP & DINAMIK HISTEREZIS TRAFO -> HELIOS 69 SUREKLI BOBINLI EQ -> LA-3A / GREEN VARI-MU** analog kanal seridi VST3 eklentisi.

## v1.1 Fiziksel Yukseltmeleri
- **Gercek Dinamik Manyetik Histerezis & Slew-Rate Fizigi (`StripTransformerCore` + `StripSlewStage`):**
  - Preamfi trafolari (`V376 Haufe`, `Helios 69 Lustraphone`, `Neve 1073 T1454 + DC-Biasli M6 LO1166`) artik hafizasiz statik kirpma yerine cekirdek manyetizasyon durumu (`mState`), kalici miknatislanma geri beslemesi (`alpha`) ve genlige bagli domain-wall direnciyle gercek B-H histerezis dongusu uretir.
  - Temiz/dusuk sinyalde sifir frekans kaybi ve birebir unity gain korunurken, yuk altinda gercek demir hafizasi ve ayrik kat slew-rate yumusamasi devreye girer.
- **Uyanmis `GREEN VARI-MU v1.1` (`Altec 436B / Abbey Road RS124` Limiting Amp):**
  - `6BC8` uzak-kesimli push-pull lamba egrisi artik tam zayiflatma ONCESINDE izgaradan surulur: `DRIVE = 0` iken tertemiz (`%0.16` THD), `-5..-12 dB` GR altina girdikce **`%1.4 - %2.6` sicak 2. + 3. harmonik** lamba dokusu uretir.
  - Hizli pena ataklarinda band-sinirli gercekci **CV Thump** (`24-145 Hz`) ve cikista `436B/RS124` histerezis trafosu eklendi.
- **`LA-3A` Cilasi:** `B11148` cikis trafosu dinamik histerezis cekirdegine ve kontrollu Class-AB slew tepkisine kavustu.
