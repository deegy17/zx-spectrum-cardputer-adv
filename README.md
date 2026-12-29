# A fork of [zx-spectrum-cardputer-external](https://github.com/AndyAiCardputer/zx-spectrum-cardputer-adv)
 to be able to save SNAs of the Memory whilst playing. 


# ZX Spectrum Emulator - Cardputer-Adv

ZX Spectrum 48K emulator for M5Stack Cardputer-Adv with built-in display (240x135).

> Looking for the external display version? See [zx-spectrum-cardputer-external](https://github.com/AndyAiCardputer/zx-spectrum-cardputer-external)

## Features

- ZX Spectrum 48K emulation (Z80 @ 3.5 MHz)
- Built-in display (240x135)
- SD card support for ROMs and games
- Keyboard input support
- Audio support (Beeper) with dual-core processing
- TAP, .SNA, and .Z80 file loading
- Screenshot functionality (BMP format)
- Pixel-perfect and zoom rendering modes
- Game folder management (/ZXgames/)

## Hardware Requirements

- M5Stack Cardputer-Adv
- SD card (optional, for loading games)

## SD Card Connection (Optional)

To load games from SD card, connect an SD card module to the EXT connector:

| SD Module Pin | Connect To | Description |
|---------------|-----------|-------------|
| **VCC** | 3.3V | Power |
| **GND** | GND | Ground |
| **SCK** | GPIO 40 (EXT PIN 7) | SPI Clock |
| **MISO** | GPIO 39 | SPI Data In |
| **MOSI** | GPIO 14 (EXT PIN 9) | SPI Data Out |
| **CS** | GPIO 12 | Chip Select |

Without SD card, the emulator runs in BASIC mode.

## Technical Specifications

- **CPU:** ESP32-S3 @ 240 MHz
- **Z80 Emulation:** 3.5 MHz
- **Memory:** 16 KB ROM + 48 KB RAM
- **Display:** Built-in 240x135, ST7789
- **Audio:** 16 kHz, double buffering, separate task on Core 1
- **SD Card:** 25 MHz SPI (optional)
- **File Support:** .SNA, .Z80, .TAP formats
- **Screenshots:** BMP 256x192, 24-bit

## Installation

1. Clone this repository
2. Open project in PlatformIO
3. Build and upload to Cardputer-Adv:
   ```bash
   pio run -t upload
   ```
4. (Optional) Insert SD card with games in `/ZXgames/` folder

## Firmware Binary

Pre-built firmware is available in the `firmware/` folder.

Flash using esptool:
```bash
esptool.py --chip esp32s3 --port /dev/cu.usbmodem* write_flash 0x10000 firmware/ZX_Spectrum_Adv_v3.138.bin
```

## Usage

- **Opt+ESC:** Open main menu
- **TAB:** Pause/Resume emulation
- **Opt+M:** Toggle sound
- **Opt+Up/Down:** Adjust volume
- **Opt+S:** Take screenshot
- **Opt+P:** Toggle Pixel Perfect mode
- **Opt+J:** Toggle joystick mapping
- **Arrow keys:** Navigate menus
- **Enter:** Select/Load
- **ESC:** Back

## Rendering Modes

- **Pixel Perfect:** Native 256x192 with pan/scroll (Opt+arrows to move viewport)
- **Zoom Mode:** Scaled view fitting 240x135 display with adjustable zoom

## Other Versions

| Version | Display | Repository |
|---------|---------|------------|
| **This version** | Built-in 240x135 | You are here |
| External display | ILI9488 480x320 | [zx-spectrum-cardputer-external](https://github.com/AndyAiCardputer/zx-spectrum-cardputer-external) |
| Original Cardputer | Built-in 240x135 | [zx-spectrum-cardputer](https://github.com/AndyAiCardputer/zx-spectrum-cardputer) |

## Based On

- Z80 Core: Santiago Romero Iglesias
- Original ESP32 Rainbow: atomic14/esp32-zxspectrum

## Credits

- **Port to Cardputer-Adv:** AndyAiCardputer
- **Development:** AI Assistant (Claude)
- **Sound improvements:** ChatGPT (GPT-4)

## License

See LICENSE file for details.
