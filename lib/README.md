# Dependencies and Libraries

This directory contains external libraries and dependencies required by the ESAP Tetris project.

## Overview

The project uses PlatformIO's library management system (`lib_ldf_mode = deep`) to automatically detect and link dependencies. All libraries are specified in [platformio.ini](../platformio.ini).

## Included Libraries

### TFT_eSPI

**Purpose:** High-performance TFT display driver for SPI-connected LCD screens

**Version:** Latest (local copy)

**Repository:** [github.com/Bodmer/TFT_eSPI](https://github.com/Bodmer/TFT_eSPI)

**Features:**

- Support for multiple display drivers (ST7796, ILI9341, ILI9488, etc.)
- Anti-aliased fonts and graphics primitives
- DMA acceleration on ESP32
- Touch screen support
- Sprite graphics buffer

**Configuration:**

- Driver: ST7796
- Resolution: 480×320 pixels
- SPI Pins: MOSI=23, SCK=18, CS=5, DC=2, RST=4
- SPI Frequency: 27 MHz

**Configuration Files:**

- [User_Setup.h](TFT_eSPI/User_Setup.h) - Display-specific settings
- [User_Setup_Select.h](TFT_eSPI/User_Setup_Select.h) - Configuration selector

## Automatically Installed Libraries

The following libraries are automatically installed by PlatformIO based on `platformio.ini` configuration:

## Build Integration

### Library Search Paths

The build system includes:

```
-I lib/TFT_eSPI       # Local TFT_eSPI header files
```

### Link Dependencies

Libraries are automatically linked during compilation based on `#include` statements and PlatformIO's deep dependency analysis mode.

## Customization

### Display Configuration

Edit [TFT_eSPI/User_Setup.h](TFT_eSPI/User_Setup.h) to:

- Change display driver
- Modify SPI pins
- Adjust display resolution
- Configure touch controller
- Enable/disable font loading

**Note:** Changes require a full rebuild:

```bash
pio run -t clean
pio run
```

## References

- [PlatformIO Library Manager](https://docs.platformio.org/en/latest/librarymanager/)
- [TFT_eSPI Documentation](https://github.com/Bodmer/TFT_eSPI)
- [Arduino ESP32 Documentation](https://docs.espressif.com/projects/arduino-esp32/en/latest/)

---

**Last Updated:** April 2026
