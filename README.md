# DLMS PRO v2.0 - Factory Grade
ESP32-S3 2-IN 4-OUT DSP. 48kHz 32-bit float.
Fitur PRO:
- Crossover per output: HPF/LPF Butterworth / Linkwitz-Riley / Bessel, slope 12/18/24 dB/oct, freq 20Hz-20kHz
- EQ 15-band per channel + Compressor + Gate + Limiter Lookahead 1ms
- Delay 0-20ms (0-6.86m), Routing matrix mix, Mute/Solo/Invert, Label channel
- Preset 10 slot dengan nama, Backup JSON, Copy channel, Factory Reset
- OTA update via WebUI, WiFi AP + STA, Ganti password, Serial + Device Name
- Clip counter, Peak Hold VU, Watchdog, DC protection via limiter
- LCD hierarchical menu + Encoder, WebUI PRO dengan RTA dan kurva crossover
Build: Arduino IDE ESP32S3 Dev Module 16MB Huge APP PSRAM OPI, atau PlatformIO.
Web: AP DLMS-ESP32S3-PRO 192.168.4.1 admin/admin
