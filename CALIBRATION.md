# CALIBRATION GUIDE - DLMS PRO
1. Hubungkan output ke analyzer, input ke generator 1kHz 0dBu.
2. Set semua EQ flat, Xover OFF, Gain 0dB, Limiter -3dB, Delay 0ms, Master 0dB.
3. Kalibrasi Input: Ukur VU WebUI 0dB saat input 0dBu. Jika selisih >0.3dB, adjust Input Gain.
4. Kalibrasi Output: Ukur output 0dBu, adjust Output Gain sampai 0dBu.
5. Delay Alignment: Ukur jarak speaker ke mic, Delay ms = jarak(m) / 343 * 1000. Contoh 2m = 5.83ms. Di WebUI sudah ada konversi meter.
6. Crossover: Untuk sub, LPF 80Hz LR24. Untuk mid-high, HPF 80Hz LR24 atau 1.2kHz LR24 untuk 2-way. Cek fase: invert jika null di crossover.
7. Limiter: Set threshold sesuai power amp. Contoh amp 500W 8ohm = 63Vrms = +38dBu. Set limiter agar tidak clip amp.
8. Simpan sebagai Preset 1 = Factory Default, Preset 2 = Venue A, dst. Backup JSON ke PC.
