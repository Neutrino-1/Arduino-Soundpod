# PICO-Soundpod
An Arduino-based MP3 player which uses a 1.3" OLED display along with DFPlayer, now compatible with **Raspberry Pi Pico 2 W**.

![Soundpod final build](https://github.com/Neutrino-1/Arduino-Soundpod/blob/master/Circuit%20diagram/SoundPod.png)

## Hardware Compatibility
- **NEW**: Raspberry Pi Pico 2 W (RP2350) with arduino-pico core
- **Legacy**: Original Arduino-compatible boards

## GPIO Pin Configuration (Pico 2 W)
- Left Button: GPIO15
- Selection Button: GPIO14  
- Right Button: GPIO13
- DFPlayer RX: GPIO16
- DFPlayer TX: GPIO17
- I2C Display: SDA=GPIO4, SCL=GPIO5 (default)

### Getting Started

#### For Raspberry Pi Pico 2 W:
1. Install the arduino-pico core by Earle F. Philhower, III
   - Add to Board Manager URLs: `https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json`
   - Install "Raspberry Pi Pico/RP2040/RP2350" from Board Manager
2. Select Board: "Raspberry Pi Pico 2 W" or "Generic RP2350"
3. Set Flash Size to "4MB (2MB FS)" to enable LittleFS for settings storage
4. Open **soundpod.ino** with Arduino IDE

#### For Legacy Arduino boards:
Open **soundpod.ino** with Arduino IDE [Tested on Arduino IDE 1.8.10 above]  
All other files will open along with it.

### Prerequisites

Arduino Libraries for DFplayer and 1.3inch OLED display:

* [DFRobotDFplayerMini](https://github.com/DFRobot/DFRobotDFPlayerMini) - by DFRobot
* [U8g2lib](https://github.com/olikraus/u8g2) - by olikraus  
* [OneButton](https://github.com/mathertel/OneButton) - by mathertel

**Note**: For Pico 2 W, settings are stored in LittleFS instead of EEPROM for RP2350 compatibility.

### Installing

Open the Arduino IDE and follow the below steps:
```
Sketch -> include library -> ManageLibrary -> *Search for the above library*
```
Or
follow the instructions on respective library repository.

### Python Script

To ransfer files to DFPlayer, the folders needs to be named 01,02.. and files needs to be named 001,002,.. 
This python script should help you in transfering the files and folders without manually renaming the files.
It also output's a 000.txt file, where all the original file names under each folder is stored.

![Soundpod final build](https://github.com/Neutrino-1/Arduino-Soundpod/blob/master/DFPlayer_Helper/DFplayer%20Helper.png)

## License

This project is licensed under the MIT License - see the [LICENSE.md](https://github.com/Neutrino-1/Arduino-Soundpod/blob/master/LICENSE) file for details

## Acknowledgments

* [Stefan Wagner](https://easyeda.com/wagiminator/attiny85-tinydfplayer-smd) Refered his code for file and folder queries.
* [kaushikrao77](https://github.com/kaushikrao77) helped in the python script
