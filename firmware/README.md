# Firmware Binary

## ZX_Spectrum_Adv_v3.138.bin

**Version:** 3.138
**Date:** 2026-05-09
**Platform:** M5Stack Cardputer-Adv (ESP32-S3)
**Display:** Built-in 240x135

### Installation

Flash using esptool:
```bash
esptool.py --chip esp32s3 --port /dev/cu.usbmodem* write_flash 0x10000 ZX_Spectrum_Adv_v3.138.bin
```

Or build from source with PlatformIO:
```bash
pio run -t upload
```
