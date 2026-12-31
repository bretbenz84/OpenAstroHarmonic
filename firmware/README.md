# OpenAstroHarmonic electronics

Use the [bill of materials](../docs/bom.md) and [housing guide](../docs/base.md) with this snapshot of the original right-hand build. Draft 28 passed a loaded motion test. Verify travel calibration for your build. The [calibration notes](../docs/validation.md) explain the new ALT reduction. A speed change alone cannot calibrate travel.

## Signal connections

| From | To |
| --- | --- |
| NEO-6 TX | OAE I²C header pin 3, GPIO22, ESP32 UART RX |
| NEO-6 RX | OAE I²C header pin 4, GPIO21, ESP32 UART TX |
| OAE GPIO15 | MPU-6050 SDA and XIAO D4 SDA |
| OAE GPIO2 | MPU-6050 SCL and XIAO D5 SCL |
| XIAO D0, D1, D2 | GC9A01A RST, CS, DC respectively |
| XIAO D8, D10 | GC9A01A SCL (SPI clock), SDA (SPI MOSI) respectively |

The OAE header marked I²C carries UART in this build. The round display uses SPI. Only the MPU-6050 and XIAO share I²C, with the XIAO at 0x42. This table covers signals only. The modules share ground.

## Controller profiles

[Configuration_local.hpp](esp32/Configuration_local.hpp) sets RA and DEC to 400 steps per revolution with 375:1 reduction and TMC2209 drivers. Tracking at boot and Wi-Fi are off. Both A4988 adjustment axes use 2,048 steps per revolution and full stepping.

| Axis | Speed (steps/s) | Acceleration (steps/s²) |
| --- | ---: | ---: |
| ALT | 500 | 1,000 |
| AZ | 800 | 2,000 |

[Tripod.hpp](xiao/src/Tripod.hpp) projects the two measured angles onto three feet 120° apart. [DialScale.hpp](xiao/src/DialScale.hpp) expands small errors near the center. [Night.hpp](xiao/src/Night.hpp) controls brightness and wake thresholds.

## Compile with PlatformIO

Run from the repository root. These commands only build images.

```powershell
pio run -d firmware/esp32 -e oaeboardv1
pio run -d firmware/xiao -e xiao
```

The ESP32 build above is for direct programming. To retain in-place updates, use the [paired build](uploader/README.md) from the beginning. The XIAO **xiao** image is the resident program. The **remote** image belongs only in the display update slot.

The ESP32 source adapts [OpenAstroTracker Firmware](https://github.com/OpenAstroTech/OpenAstroTracker-Firmware) V1.13.17 from the OAE branch. See the [upstream MIT license](esp32/LICENSE) and component notices. The repository geometry terms apply separately.
