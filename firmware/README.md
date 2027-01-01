# Open AstroWedge PA electronics

Use the [bill of materials](../docs/bom.md) and [housing guide](../docs/base.md) to install the electronics. After wiring, [calibrate the 9:1 altitude drive](../docs/calibration.md). Changing motor speed alone does not set travel per degree.

## Preferred display for new builds

Use the [ESP32-2424S012C-I touchscreen](touch/README.md) with the `oaetouch` OAE V1 build. Choose `touch_left` for the left housing or `touch` for the right. For USB-only simulation, choose `demo_left` or `demo`. See [all nine screens](../docs/previews/touchscreen.png). Check housing and plug clearance and test the connection before installing the panel.

## Signal connections

| From | To |
| --- | --- |
| GPS TX | OAE I²C header pin 3, GPIO22, ESP32 UART RX |
| GPS RX | OAE I²C header pin 4, GPIO21, ESP32 UART TX |
| OAE GPIO15 | MPU-6050 SDA and either C3 P1 RX (GPIO20) or XIAO D4 |
| OAE GPIO2 | MPU-6050 SCL and either C3 P1 TX (GPIO21) or XIAO D5 |
| XIAO D0, D1, D2 | GC9A01A RST, CS, DC respectively |
| XIAO D8, D10 | GC9A01A SCL (SPI clock), SDA (SPI MOSI) respectively |

Both GPS options use these UART pins. The OAE header marked I²C carries UART in this build. The MPU-6050 shares I²C with one display controller. The C3 uses 0x43 and the XIAO uses 0x42. Follow the [C3 power and P1 instructions](touch/README.md#wiring) before connecting the touchscreen. The external SPI connections apply only to the XIAO. This table covers signals only. The modules share ground.

## GPS and BeiDou

The default target is the ATGM336H-5N family using 9,600 baud, 8N1. Wire by signal name, leave PPS open and verify the breakout's supply and logic levels before connecting it. No configuration commands are sent at boot. For a NEO-6, set `GPS_ATGM336H` to 0 in [Configuration_local.hpp](esp32/Configuration_local.hpp) and rebuild.

* `:gD#` retains the 12-field GPS1 report. Count combined GN satellites when available, otherwise use GPS plus the most recent BD or GB count. Counts expire after 10 seconds. Increasing valid sentence counts without a fix confirm the receive path even indoors.
* With the ATGM profile, `:gV#` polls PCAS06 software version and `:gM#` polls the receiver mode. Use `:gB#` to try binary CASIC MON-VER. Issue one request at a time, then read `:gR#` every 250 ms until it stops reporting WAIT (3.5 second timeout). The legacy NEO profile still uses UBX for `:gV#`.
* `:gI#` shows the last probe detail. A checksum-valid `RX,NACK,10,4` means the receiver heard and rejected the binary version query. NMEA alone confirms only the path from GPS TX to ESP32 RX. Neither a version nor a mode query needs a satellite fix.
* On the ATGM profile, read `:gE#` for the latest checksummed antenna alert and its age in milliseconds. `ANT,NONE#` means no alert has arrived since boot. An active antenna can report OK, OPEN or SHORT. OK confirms electrical detection only. A passive antenna can read OPEN even when attached.
* Send `:gH#` once to request CASIC MON-HW, then poll `:gS#` until WAIT clears. A valid reply includes the antenna state, raw code, three noise readings and three automatic gain control readings. Some receivers reject this query with NACK while still sending antenna alerts. Use `:gE#` in that case.
* The paired build accepts a one-time position estimate on explicit request while parked. It translates ECEF centimeters to CASIC AID-INI meters. A sent packet does not confirm a fix or persistent storage. No site coordinates are embedded.
* Mount synchronization requires fresh valid position, time and date. Bench-check the actual receiver before relying on it for alignment.

[CASIC receiver protocol, sections 2.13.1, 2.14.1 and 2.14.2](https://www.espruino.com/forumattachments/68b597874e0a617692ebebc6a878032f76b34272.pdf)

## Controller profiles

[Configuration_local.hpp](esp32/Configuration_local.hpp) sets RA and DEC to 400 steps per revolution with 375:1 reduction and TMC2209 drivers. Tracking at boot and Wi-Fi are off. Both A4988 adjustment axes use 2,048 steps per revolution and full stepping.

| Axis | Speed (steps/s) | Acceleration (steps/s²) |
| --- | ---: | ---: |
| ALT | 800 | 2,000 |
| AZ | 800 | 2,000 |

ALT direction is inverted for the reversed motor mounting. ALT uses two 16T-to-48T stages, a 60 mm pivot drop and a 1.25 mm screw lead. At center, 2,048 x 9 x (2 pi x 60 / 360) / 1.25 gives 15,441.6 steps per degree, or 257.36 steps per arcminute. This replaces the OAE 128 mm direct-drive model. Do not apply another belt multiplier in the alignment software.

## Choose the screen side

The table below covers the alternative XIAO level display. For the touchscreen, use the [C3 builds](#preferred-display-for-new-builds).

Stand behind the rear thrust block and look toward the curved motor cover with the mount upright. Choose the row that matches your [printed housing and carrier](../README.md#choose-your-screen-side). Both sides use the **same ESP32 firmware**. If you fitted the screen blank and have no XIAO, skip the display build.

| Screen side | First USB install / recovery | Update through ESP32 | Looking directly at the upright dial |
| --- | --- | --- | --- |
| [Left](../docs/left.md) | `xiao_left` | `remote_left` | N left, E upper right, W lower right |
| [Right](../docs/base.md) | `xiao_right` | `remote_right` | N right, W upper left, E lower left |

The left assembly turns the panel and the MPU-6050 by 180° relative to the right assembly, keeping the same sensor face up. The profile sets the LCD rotation, compass letters, dot movement and both sensor signs together. The ESP32 applies the saved zero offsets before the XIAO calculates which leg to adjust. Changing the screen side leaves motor direction and gearing unchanged.

**Check before closing the base.** With the base unloaded and supported, confirm the text is upright. Lower the north side slightly. The dot should move toward N and the cue should say **RAISE N**. Repeat from level for the west and east legs. If the labels are correct but the cue is reversed, check the MPU orientation against the assembly guide. Recalibrate after remounting the sensor.

[Tripod.hpp](xiao/src/Tripod.hpp) projects the two measured angles onto three feet 120° apart. [DialScale.hpp](xiao/src/DialScale.hpp) expands small errors near the center. [Night.hpp](xiao/src/Night.hpp) controls brightness and wake thresholds.

## Level calibration and diagnostics

Level the tripod with an independent reference and let the base settle. Read `:XLGC#` repeatedly and average the raw pitch and roll in degrees. Send `:XLSP<pitch>#` and `:XLSR<roll>#` with the signed averages in place of the placeholders. Read `:XLGR#` to verify the stored pair. The ESP32 subtracts these values before transmitting tilt to the XIAO. A custom button with fixed values will write those same values on every click.

Use `:XLGD#` to compare two snapshots. After LV1 the fields are uptime in milliseconds, good samples, NACKs, timeouts, other errors, rejected samples, probes, display write errors, invalid frames and age of the last good sample in milliseconds. The ESP32 retries sensor reads in a separate task. The XIAO handles one I²C event per interrupt and uses a two-second watchdog to recover from a stalled display loop.

## Compile with PlatformIO

Run from the repository root. For the preferred touchscreen, build the mount and one matching panel image.

```sh
pio run -d firmware/esp32 -e oaetouch
pio run -d firmware/touch -e touch_left  # Left housing
pio run -d firmware/touch -e touch       # Right housing
```

For the alternative XIAO setup, build the mount and choose one XIAO line.

```powershell
pio run -d firmware/esp32 -e oaeboardv1
pio run -d firmware/xiao -e xiao_left    # Left housing
pio run -d firmware/xiao -e xiao_right   # Right housing
```

Find each display binary under `firmware/xiao/.pio/build/<environment>/firmware.bin`. Use only the **xiao_** build for direct USB installation. It also controls the recovery screen during updates. The **remote_** build changes the active display through an already paired ESP32 and leaves the resident recovery screen unchanged. To update both, install the matching resident image via USB.

For in-place updates, use the [paired ESP32 and display packaging instructions](uploader/README.md) from the beginning. The `oaeboardv1` build above has no updater. Existing commands using `xiao` and `remote` still build the **left** layout.

The ESP32 source adapts [OpenAstroTracker Firmware](https://github.com/OpenAstroTech/OpenAstroTracker-Firmware) V1.13.17 from the OAE branch. See the [upstream MIT license](esp32/LICENSE) and component notices. The repository geometry terms apply separately.
