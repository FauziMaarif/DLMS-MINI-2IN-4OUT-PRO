# FACTORY TEST PROCEDURE - DLMS PRO v2
QC 100% sebelum kirim. Checklist per unit, Serial dicatat.

## 1. Visual & Solder
- Cek solder PCM1808, PCM5102A x2, ESP32-S3, LCD, Encoder. No bridge, no cold joint.
- Cek Elco polaritas, AMS1117, Buck, 100nF dekat IC.

## 2. Power Test
- Input 12V 2A, ukur: Buck out 5.0V +-0.1V, AMS1117 out 3.30V +-0.05V
- Arus idle < 280mA, tanpa suara clip.
- Cek panas: Buck dan AMS1117 < 55C setelah 10 menit.

## 3. Clock Test
- Osiloskop: MCLK GPIO4 = 12.288MHz, BCLK = 3.072MHz, LRCK = 48.000kHz
- Duty 50% +-5%, jitter < 50ps.

## 4. Audio Test (Audio Precision / REW)
- Input 1kHz 0dBu -> Output 0dBu +-0.2dB, THD+N < 0.01% (A-weighted)
- SNR > 105dB, Crosstalk < -90dB, Flat 20Hz-20kHz +-0.3dB dengan EQ flat, Xover OFF
- Crossover: Set LR24 HPF 80Hz, cek -6dB di 80Hz, -24dB/oct di 40Hz dan 160Hz. Set LPF 1.2kHz LR24, cek -6dB di 1.2kHz.
- Limiter: Input +12dB, output tidak melebihi -3dB threshold, no clip hard.
- Delay: Set 5ms, ukur delay 5.0ms +-0.1ms dengan loopback.
- Routing: A->OUT1, B->OUT2, Mix A+B -> OUT3, cek benar.

## 5. WebUI & LCD Test
- AP muncul DLMS-ESP32S3-PRO, login admin/admin, WebSocket VU jalan, slider EQ respon <100ms
- LCD VU jalan, Encoder putar/klik/tahan semua fungsi
- Preset Save/Load 10 slot, Copy OUT1->OUT2, Backup JSON, OTA upload dummy .bin
- Factory Reset kembali ke default

## 6. Burn-in
- 2 jam pink noise -10dB, cek tidak reboot, tidak thermal throttle, clip counter 0.
- Stempel QC PASS + Serial di label.
