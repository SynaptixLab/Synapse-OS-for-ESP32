# Library map and release curation
Source: exact unique include directives from Main(20261102-023444).cpp. This is not yet an exhaustive inventory of all historical distros. Versions and licenses are not
verified. Links are upstream project identifiers, not tested downloads. None of these legacy optional libraries is required by the portable header.

| Header | Category | Purpose / acquisition |
|---|---|---|
| `Arduino.h` | ESP32 platform | Arduino-ESP32 / ESP-IDF platform package |
| `TFT_eSPI.h` | Third party | https://github.com/Bodmer/TFT_eSPI |
| `RAK14014_FT6336U.h` | Driver / project-local | Recover exact source, upstream origin, version and license; do not substitute by name alone |
| `PCF85063A-SOLDERED.h` | Driver / project-local | Recover exact source, upstream origin, version and license; do not substitute by name alone |
| `Adafruit_NeoPixel.h` | Third party | https://github.com/adafruit/Adafruit_NeoPixel |
| `Wire.h` | ESP32 platform | Arduino-ESP32 / ESP-IDF platform package |
| `Adafruit_SSD1306.h` | Third party | https://github.com/adafruit/Adafruit_SSD1306 |
| `esp_heap_caps.h` | ESP32 platform | Arduino-ESP32 / ESP-IDF platform package |
| `esp_system.h` | ESP32 platform | Arduino-ESP32 / ESP-IDF platform package |
| `SynaptixNavigational.h` | Synaptix Lab | Navigation / orientation; curate before release |
| `SynaptixTime.h` | Synaptix Lab | RTC abstraction; header and implementation located, license review needed; curate before release |
| `SynaptixBarcode128.h` | Synaptix Lab | Barcode generation; curate before release |
| `SynaptixPNG.h` | Synaptix Lab | PNG decoding; curate before release |
| `SynaptixSymphony.h` | Synaptix Lab | Music / sound; curate before release |
| `SynaptixGM65.h` | Synaptix Lab | Scanner UART protocol; curate before release |
| `SynaptixPIL.h` | Synaptix Lab | Part inventory import; curate before release |
| `SynaptixLineSequencer.h` | Synaptix Lab | Line sequencing; curate before release |
| `functional` | Standard C/C++ | Toolchain |
| `new` | Standard C/C++ | Toolchain |
| `cstring` | Standard C/C++ | Toolchain |
| `stdint.h` | Standard C/C++ | Toolchain |
| `stdio.h` | Standard C/C++ | Toolchain |
| `string.h` | Standard C/C++ | Toolchain |
| `vector` | Standard C/C++ | Toolchain |
| `algorithm` | Standard C/C++ | Toolchain |
| `ctype.h` | Standard C/C++ | Toolchain |
| `math.h` | Standard C/C++ | Toolchain |
| `ArduinoJson.h` | Third party | https://arduinojson.org/ |
| `SD.h` | ESP32 platform | Arduino-ESP32 / ESP-IDF platform package |
| `SPIFFS.h` | ESP32 platform | Arduino-ESP32 / ESP-IDF platform package |
| `SPI.h` | ESP32 platform | Arduino-ESP32 / ESP-IDF platform package |
| `mp3dec.h` | Driver / project-local | Recover exact source, upstream origin, version and license; do not substitute by name alone |
| `I2C_Driver.h` | Driver / project-local | Recover exact source, upstream origin, version and license; do not substitute by name alone |
| `driver/spi_master.h` | ESP32 platform | Arduino-ESP32 / ESP-IDF platform package |
| `QMI8658.h` | Driver / project-local | Recover exact source, upstream origin, version and license; do not substitute by name alone |
| `CSE_CST328.h` | Driver / project-local | Recover exact source, upstream origin, version and license; do not substitute by name alone |
| `driver/i2s.h` | ESP32 platform | Arduino-ESP32 / ESP-IDF platform package |
| `WireSlave.h` | Driver / project-local | Recover exact source, upstream origin, version and license; do not substitute by name alone |
| `WireUnpacker.h` | Driver / project-local | Recover exact source, upstream origin, version and license; do not substitute by name alone |
| `WireSlaveRequest.h` | Driver / project-local | Recover exact source, upstream origin, version and license; do not substitute by name alone |

## Custom library release checklist





For each library recover .h/.cpp, transitive dependencies, examples, tests, library.properties, version, author credits and license. Audit embedded third-party code and
assets. Do not publish until approved.

- [ ] SynaptixNavigational.h: Navigation / orientation
- [ ] SynaptixTime.h: RTC abstraction; header and implementation located, license review needed
- [ ] SynaptixBarcode128.h: Barcode generation
- [ ] SynaptixPNG.h: PNG decoding
- [ ] SynaptixSymphony.h: Music / sound
- [ ] SynaptixGM65.h: Scanner UART protocol
- [ ] SynaptixPIL.h: Part inventory import
- [ ] SynaptixLineSequencer.h: Line sequencing

## Additional distro audit
Review Pegasus/Audity, Unit-0, ARTIX, CyberShark and other firmware sources for additional custom and external libraries. Names and dependencies beyond the recovered
source are not asserted as verified.
