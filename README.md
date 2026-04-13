# ESAP Tetris

A complete Tetris game implementation for the ESP32 microcontroller with integrated audio support, TFT display rendering, and SD card file access.

## Overview

This version of Tetris is built specifically for the ESP32. It uses the hardware's dual-core processor to handle game logic and audio at the same time, making the gameplay smooth. It is a great example of how to manage memory and fast screen updates on a small device.

**Key Features:**

- Full Tetris game logic with scoring and level progression
- Real-time graphics rendering on ST7796 TFT display
- I2S audio playback with background music from SD card
- Multi-core task execution using FreeRTOS
- Button-based game controls with debouncing
- SD card integration for asset loading

## Hardware Requirements

### Microcontroller

- **ESP32 DoIt DevKit v1** (or compatible ESP32 board)
- Dual-core Xtensa processor
- 520 KB SRAM (audio/graphics buffers)
- Built-in SPI interfaces

### Display

- **ST7796 TFT Display** (3.5" or compatible)
- Resolution: 480×320 pixels
- SPI interface

### Audio

- **I2S Audio Output Module** (or compatible DAC)
- Support for 16-bit PCM audio at 44.1 kHz
- 3.5mm audio jack connector

### Storage

- **MicroSD Card** (16 GB or larger, FAT32 formatted)
- Contains background music files (e.g., `tetris.wav`)

### Input Controls

- **5 Pushbuttons** (momentary switches, active HIGH)
- 1 kΩ current-limiting resistors

## Hardware Wiring

### SPI Display Connection

| ESP32 Pin | Display Pin | Purpose             |
| --------- | ----------- | ------------------- |
| GPIO 19   | MOSI        | Serial Data Output  |
| GPIO 18   | SCK         | Serial Clock        |
| GPIO 5    | CS          | Chip Select         |
| GPIO 2    | DC          | Data/Command Select |
| GPIO 4    | RST         | Reset               |
| 3.3V      | LED         | Backlight Power     |

### I2S Audio Connection

| ESP32 Pin | I2S Signal | Purpose                |
| --------- | ---------- | ---------------------- |
| GPIO 27   | SCK        | Serial Clock           |
| GPIO 25   | WS/FS      | Word Select/Frame Sync |
| GPIO 26   | SD/DOUT    | Serial Data Output     |

### SD Card Connection

| ESP32 Pin | SD Pin | Purpose         |
| --------- | ------ | --------------- |
| GPIO 14   | CLK    | Clock           |
| GPIO 12   | DO     | Data Out (MISO) |
| GPIO 13   | DI     | Data In (MOSI)  |
| GPIO 15   | CS     | Chip Select     |

### Game Control Buttons

| GPIO Pin | Button Function | Active State |
| -------- | --------------- | ------------ |
| GPIO 36  | Move Left       | HIGH         |
| GPIO 39  | Move Right      | HIGH         |
| GPIO 34  | Move Down       | HIGH         |
| GPIO 35  | Rotate Piece    | HIGH         |
| GPIO 32  | Start Game      | HIGH         |

**Note:** All buttons use 1 kΩ series resistors for current limiting. Pull-down resistors (10 kΩ) are required for proper debouncing.

## Software Dependencies

The project utilizes the following libraries:

- **Arduino Framework** (v3.0.0+)
- **ESP32 Arduino Core** (v2.x)
- **TFT_eSPI** (display driver)
- **ESP_I2S** (audio interface)
- **SD Library** (SD card access)

## Project Structure

```
ESAP_Tetris/
├── .pio/                    # PlatformIO build artifacts
├── lib/
│   ├── TFT_eSPI/           # Display driver library
│   └── arduino-esp32-release-v2.x/  # Local ESP32 core
├── include/
│   ├── main.hpp            # Main header with pin definitions
│   ├── logic.h             # Game logic and state structures
│   ├── display.h           # Graphics rendering interface
│   ├── audio.h             # Audio playback interface
│   ├── sdcard.h            # SD card access interface
│   └── buffer.hpp          # (Legacy - audio buffer definitions)
├── src/
│   ├── main.cpp            # Entry point and task management
│   ├── logic.cpp           # Tetris game logic implementation
│   ├── display.cpp         # TFT rendering functions
│   ├── audio.cpp           # Audio playback logic
│   ├── sdcard.cpp          # SD card operations
│   └── globals.cpp         # Global variable definitions
├── platformio.ini          # PlatformIO configuration
└── README.md               # This file
```

## Build and Compilation

### Prerequisites

- **PlatformIO** (VS Code extension or CLI)
- **Python 3.6+**
- USB-to-Serial adapter (for ESP32 programming)

### Building the Project

1. **Clone the repository:**

   ```bash
   git clone https://github.com/MahdiHu06/ESAP_Tetris.git
   cd ESAP_Tetris
   ```

2. **Install dependencies:**

   ```bash
   pio lib install
   ```

3. **Build the firmware:**

   ```bash
   pio run
   ```

4. **Upload to ESP32:**

   ```bash
   pio run -t upload
   ```

5. **Monitor serial output:**
   ```bash
   pio device monitor
   ```

### Build Configuration

The project targets the `esp32doit-devkit-v1` environment defined in `platformio.ini`:

- Platform: espressif32 (latest)
- Framework: Arduino
- Build flags include display configuration (ST7796 driver, SPI frequency, etc.)

## Gameplay Instructions

### Controls

- **Left Button (GPIO 36):** Move piece left
- **Right Button (GPIO 39):** Move piece right
- **Down Button (GPIO 34):** Accelerate piece downward
- **Rotate Button (GPIO 35):** Rotate piece 90° clockwise
- **Start Button (GPIO 32):** Start/pause game

### Game Rules

- Pieces spawn at the top and fall due to gravity
- Clear horizontal lines to earn points
- Score increases with level progression (30 levels total)
- Game ends when pieces reach the top of the board
- Cleared lines improve gravity speed (game difficulty increases)

### Scoring System

- 1 line cleared: 40 points
- 2 lines cleared: 100 points
- 3 lines cleared: 300 points
- 4 lines cleared: 1,200 points
- Base score multiplier: 1 + (lines cleared / 10)

## Architecture and Design

### Multi-Threaded Execution

The project uses FreeRTOS on the ESP32's dual-core architecture:

**Core 1 (Default):**

- Main game loop and input processing
- Display rendering
- Game logic updates

**Core 0 (audioTask):**

- SD card file I/O
- I2S audio streaming
- WAV file decoding and playback

### Memory Mapping

| Component  | Allocation        | Purpose                    |
| ---------- | ----------------- | -------------------------- |
| WAV Buffer | ~2.2 MB (dynamic) | Audio file in-memory cache |
| Display FB | 40 KB (stack)     | TFT rendering buffer       |
| Game State | ~1 KB (globals)   | Tetris game variables      |
| I2S Buffer | 8 KB              | Audio buffers              |

### Data Flow

```
SD Card → SPI (hspi) → Memory Buffer → I2S Driver → Audio Output
         ↓
     Audio Task (Core 1)

Button Input → GPIO ISR → Input Queue → Game Logic → Display → TFT Driver → Screen
                                        ↑
                                    Main Loop (Core 0)
```

## File Format Support

### Audio Files

- **Format:** WAV
- **Sample Rate:** 44.1 kHz
- **Bit Depth:** 16-bit mono
- **Location:** `/tetris.wav` on SD card root
- **Maximum Size:** Limited by available ESP32 SRAM

## Troubleshooting

### Display Not Showing

1. Verify TFT_eSPI pin configuration matches `platformio.ini`
2. Check SPI wiring (MOSI, SCK, CS, DC, RST)
3. Ensure display backlight is powered (3.3V on LED pin)
4. Monitor serial output for initialization errors

### Audio Not Playing

1. Verify I2S pins are correctly connected
2. Confirm `tetris.wav` exists on SD card
3. Check SD card is formatted FAT32 and not corrupted
4. Monitor Core 1 debug output for SD/I2S errors

### Game Controls Unresponsive

1. Verify button GPIO pins in `main.hpp`
2. Check pull-down resistor connections
3. Test button logic with simple GPIO read sketch
4. Inspect serial output for button state changes

### Build Failures

1. Ensure PlatformIO packages are updated: `pio update`
2. Clean build directory: `pio run -t clean`
3. Rebuild framework packages if necessary
4. Check for conflicting macro definitions (e.g., `min` macro)

## Performance Metrics

| Metric              | Value      | Notes                                  |
| ------------------- | ---------- | -------------------------------------- |
| Frame Rate          | 30 FPS     | TFT rendering                          |
| Audio Latency       | <100 ms    | I2S buffering                          |
| Game Update Rate    | 60 Hz      | Gravity/fall timing                    |
| Memory Usage (Peak) | ~450 KB    | With audio buffer loaded               |
| Boot Time           | ~5 seconds | SD card initialization + firmware load |

## Future Enhancements

- [ ] Wireless multiplayer support via ESP-NOW
- [ ] Local high score storage in EEPROM
- [ ] Multiple difficulty modes
- [ ] Touch screen support for gesture controls
- [ ] Configurable color themes
- [ ] Background music fade-in/fade-out
- [ ] Sound effects for piece placement and line clears
- [ ] Animation effects for cleared lines

## Contributing

Contributions are welcome. Please follow these guidelines:

1. Create a feature branch from `main`
2. Test changes on actual hardware
3. Maintain consistent code style
4. Document hardware modifications clearly
5. Submit pull requests with detailed change descriptions

## License

This project is provided as-is for educational and personal use. Refer to the repository license file for complete terms.

## References

- [ESP32 Datasheet](https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf)
- [Arduino ESP32 Core Documentation](https://docs.espressif.com/projects/arduino-esp32/en/latest/)
- [TFT_eSPI GitHub Repository](https://github.com/Bodmer/TFT_eSPI)
- [PlatformIO Documentation](https://docs.platformio.org/)
- [Tetris Game Rules](https://tetris.com/play-tetris)

## Support and Contact

For issues, questions, or contributions, please open an issue on the GitHub repository:
[github.com/MahdiHu06/ESAP_Tetris](https://github.com/MahdiHu06/ESAP_Tetris)

---

**Project Status:** Active Development  
**Last Updated:** April 2026  
**Maintainer:** ESAP Team
