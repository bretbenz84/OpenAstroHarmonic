# Round touchscreen hand controller

The DIYmalls / Guition ESP32-2424S012C-I combines an ESP32-C3, a 240 × 240 GC9A01 display and a CST816 touch controller. This is the preferred display for new builds. It replaces the XIAO and its display. The OAE V1 still owns all motion, tracking, GPS and level sensing. No laptop, phone or wireless network is needed during setup.

**Bench validation is pending.** The default builds use the original right-hand sensor orientation. Use the [touchscreen housing and fit sample](../../stl/optional/touch/README.md) and omit the XIAO carrier. Verify your board revision, screen orientation, sensor signs and connector pinout before installation.

![Six main pages and three settings views in the left-hand demo](../../docs/previews/touchscreen.png)

## Try the screen alone

Build the standalone **demo** environment with just the C3 on USB-C. The simulation uses the same interface as the connected build without a demo label. This build omits the external mount I²C callbacks and runs a simulated mount in RAM. Restart to reset the simulation. Flash the regular **touch** environment to use real hardware.

```sh
pio run -d firmware/touch -e demo -t upload
```

Tap the small side arrows to cycle through six pages. Swipes still work. GPS shows a simulated MOUNT SITE before acquiring a sample Sacramento fix after four seconds. The simulated mount automatically syncs the sample evening clock and shows PST with its offset. Hold SYNC GPS for one second to resync. Tap the LEVEL dial to place the bubble. Tap a ring to try its tilt value or the center to try PERFECT. In the demo, tap and release ZERO LEVEL to center the bubble. The connected build requires a one-second hold. Brightness and dimming affect the real display.

Hold SET HOME, slew RA or DEC, then hold GO HOME to return to the saved coordinates. Try STOP during a return, or turn tracking on and check that slewing is blocked. ALT and AZ change independent counters. The simulated motion is accelerated for visibility and does not predict real travel or stopping distance.

## Right-hand screen

Use `demo` for USB simulation or `touch` with the `oaetouch` mount. The [right-hand preview](../../docs/previews/touchscreen-right.png) shows N at right, W at upper left and E at lower left. Select the build that matches the sensor installation.

## Left-hand screen

Use `demo_left` for USB-only simulation or `touch_left` with the same `oaetouch` mount firmware. Both left builds rotate the whole interface 90° counterclockwise and remap touch. The dial shows N at left, E at upper right and W at lower right.

The [left housing](../../docs/left.md) turns the MPU-6050 180° with headers inward. The panel reverses both calibrated axes for leg selection. The dial also turns 180°, so the bubble still follows a demo tap. Leave the mount signs unchanged. On a real level base, zero the sensor and then raise each foot separately enough to exceed 0.5°. Check that the corresponding marker lights and the instruction says LOWER for that foot.

## Choose a pair

| Mount environment | Display environment | Update method |
| --- | --- | --- |
| esp32 / oaetouch_paired | touch / touch_left_ota or touch_ota | [Signed screen updates over P1](../uploader/C3.md) |
| esp32 / oaetouch | touch / touch_left or touch | Direct USB to each board |
| esp32 / oaeboardv1 | xiao / xiao_left or xiao_right | Original direct USB |
| esp32 / paired | xiao / xiao | Existing [signed update procedure](../uploader/README.md) |

The paired touchscreen builds use the same wires as the direct USB builds. The new builds use address 0x43 and a different protocol. The original level uses 0x42. Keep the two systems separate. Flashing oaetouch over a paired mount removes the signed update service. Retain your original pairing files and keys before switching. Never send a C3 image to the XIAO updater.

From the Open AstroWedge PA repository root, compile both projects with PlatformIO.

```sh
pio run -d firmware/touch -e touch
pio run -d firmware/esp32 -e oaetouch
```

Disconnect motor power. Connect one USB programming port at a time. Flash the C3 first, then the mount. If necessary specify the correct port with `--upload-port`.

```sh
pio run -d firmware/touch -e touch -t upload
pio run -d firmware/esp32 -e oaetouch -t upload
```

With just the C3 on USB, expect **NO MOUNT**. Tap either arrow to change pages. A held touch should draw a circle at your finger on the disconnected pages. Check the four directions before wiring. To go back to the XIAO, restore its original wiring and corresponding mount build.

## Wiring

Power the touchscreen through **USB-C at 5 V**. Use the separate four-pin P1 lead for ground and I²C. Disconnect the mount supply and both USB cables before soldering or changing connections.

### USB-C power from the OAE V1

1. Dry-fit a low-profile USB-C male pigtail in the screen before bonding the glass. Check plug depth, wire bend and lid clearance. Identify VBUS and GND from the plug markings or a continuity check with an unpowered USB breakout. The colors in the P1 table below apply only to the screen's four-pin lead.
2. Solder the pigtail to a matching OAE **POWERPINS** lead as shown below. Insulate each joint and any unused conductors separately. Secure the cable so it cannot pull on the screen socket.

   | OAE V1 POWERPINS | USB-C pigtail |
   | --- | --- |
   | Pin 1, regulated +5 V | VBUS (+5 V) |
   | Pin 2, GND | GND |
   | Pin 3, GND | Spare |
   | Pin 4, +12 V | **Leave disconnected. 12 V can damage the screen.** |

3. Leave the screen unplugged. Power the OAE and measure the assembled lead at a USB-C breakout or accessible test points. With the meter's black probe on GND and red probe on VBUS, confirm **+5 V**. Stop if the voltage or polarity is wrong.
4. Turn off the OAE, connect the pigtail and P1, then power up. Leave the two-pin battery socket empty. To flash the screen, power down, unplug P1 and replace the pigtail with a USB data cable to the computer.

### Four-pin P1 lead

These colors were observed on the supplied DIYmalls ESP32-2424S012C-I V1.2 lead. Match each wire to the **PCB label** before connecting it. Other cables may use different colors. The firmware uses the RX and TX pins for I²C alongside the MPU-6050.

| P1 wire | Screen marking | OAE V1 connection |
| --- | --- | --- |
| Black | GND | Common GND |
| White | 3.3V | **Leave disconnected and insulate separately. Never apply 5 V.** |
| Green | TX / GPIO21 | GPIO2 (SCL) |
| Red | RX / GPIO20 | GPIO15 (SDA) |

Use 3.3 V bus logic. Check idle levels and shared pull-ups with the MPU-6050 connected. GPIO21 can emit UART boot output before the C3 firmware takes control. Check reset behavior and avoid bus contention, especially if either board can reset independently. Verify the mount boots with the bus attached. Do not use a serial adapter on P1 while connected. The OAE header labeled I²C on GPIO22/21 remains the GPS UART.

The C3 firmware uses hardware I²C peripheral mode on P1. Touch uses software I²C on the existing internal SDA 4 and SCL 5 traces, with reset on 1. The display uses SPI clock 6, MOSI 7, CS 10, DC 2 and backlight PWM 3. No internal rewiring is intended.

## Field setup

Tap the left or right edge near the arrows. Button backgrounds brighten on contact. For a hold action, keep pressing until the bar fills. The result appears after acknowledgment. STOP acts on contact and STOP SENT confirms the request, not physical standstill. The pages wrap in both directions. **STOP** sends a software stop for all four axes and tracking. It needs a functioning link and controller. Keep a physical power cutoff within reach. A stop can include deceleration.

1. **TIME** shows local time, date, time zone, UTC and clock sync status. Tap the large local clock to toggle the saved 24-hour or AM/PM display. UTC stays in 24-hour format. Wait for CLOCK SYNCED before setting home.
2. **GPS** shows FIX or NO FIX, satellites IN VIEW, satellites USED in the fix and latitude and longitude with compass directions. Missing satellite counts display as dashes. IN VIEW needs the newer mount telemetry. A receiver can see satellites while using zero for a fix. After signal loss, LAST FIX keeps the latest GPS coordinates in RAM until a new fix, restart or reconnect. Before the first fix, MOUNT SITE shows the mount’s single saved location at its stored precision of 0.01° when both coordinates are available. It can come from GPS or desktop configuration and has no timestamp. Factory defaults are hidden. A saved site does not sync time or count as a live fix. The first fresh GPS fix sets the site, clock, date and zone automatically during standalone setup. Hold SYNC GPS for one second to resync manually. Manual sync clears the explicit home confirmation. Verify the physical home reference after a hemisphere change.
3. **LEVEL** shows 0.5°, 1°, 2° and 4° rings. The highlighted leg and correction assume an equilateral tripod. Set the horizontal center-to-foot radius in Settings → Mount. The default is 19 inches. Above 5° the dial reads COARSE. LEVEL appears within 0.5° and PERFECT within 0.1°. Hold ZERO LEVEL for one second only on an independently leveled base. This writes sensor offsets to the mount. LEVEL ZEROED appears for one second after a successful acknowledgment. While moving or tracking, the status replaces ZERO LEVEL and calibration is disabled.
4. **RA / DEC** combines slewing, tracking and home controls. Power up with the counterweight down and the telescope pointed at the pole. GO HOME and PARK use the controller’s existing axis zero. SET HOME is optional and redefines zero at the current position without moving ALT/AZ. The controller retains configured homing offsets across restarts, but does not recover the physical axis positions. Verify the starting pose after a restart, lost steps or manual displacement. If necessary, align physically and hold SET HOME for one second. Hold GO HOME to return to that reference while preserving the tracking choice. Hold the upper-left TRK button for one second to start or stop tracking. Hold the upper-right PARK button for two seconds to stop tracking, return home and apply any configured parking offsets. PARKING acknowledges the request. Wait for the mount to finish moving. The central STOP interrupts parking. For standalone use, starting tracking performs the same operation as firmware Unpark. If parked through ASCOM, unpark through that client so its driver clears its own parked state.
5. **ALT / AZ** shows raw step counts for optional manual adjustment.
6. **SETTINGS** has Display, Mount, Bluetooth (phone builds) and About. Tap a row to cycle its value. BACK returns to the menu. The side arrows still switch pages.

Both motor pages use the same centered controls. With tracking off, hold a direction for 0.2 seconds to start and release to stop. The four curved regions surrounding STOP use the selected slew speed. Leaving the pressed region cancels a slew. Verify motor signs on the assembly.

During desktop control the panel gives serial commands priority. Every complete serial command interrupts a held slew and blocks new panel actions other than STOP for two seconds. Continuous polling can keep this lock active. Disconnect desktop clients for standalone setup. Do not issue competing GoTo, park or alignment commands from two controllers. Reference and GPS sync indicators record panel actions this boot and do not verify subsequent desktop changes.

## Settings

Settings are stored on the touchscreen in ESP32 nonvolatile storage. Changes apply immediately. A NOT SAVED warning means the new value is only in RAM. Demo and connected builds share the same preferences. Home, motion and tracking state are never saved as preferences.

| Menu | Setting | Choices | Default |
| --- | --- | --- | --- |
| Display | Brightness | Low, Medium, High | Medium |
| Display | Auto dim | 30 seconds, 60 seconds, 5 minutes, Off | 60 seconds |
| Display | Screen sleep | 5 minutes, 15 minutes, Never | Never |
| Display | Clock format | 12 or 24 hours | 24 hours |
| Mount | Slew speed | Slow, Medium, Fast | Fast |
| Mount | Sleep while tracking | 30 seconds, Off | 30 seconds |
| Mount | Tripod radius | Inches or millimeters | 19 in |
| Mount | Units | Metric or Imperial | Imperial |

### Screen language

On Bluetooth panel 1.4.0 or standalone panel 1.2.0, open **Settings → Language** (globe). Tap the arrows to see more choices. Tap a language to apply and save it. The language names always use their own scripts. English is the default. This setting survives restarts and phone connections.

With the Bluetooth build, Open AstroWedgePA Control 0.4.2 or newer also offers **Settings → Display → Screen language**. The phone reads the saved choice on connection. Changing it on either device updates the other. The iPhone app keeps its own language. Update only the screen using the matching orientation and existing update method. No motion controller update is required.

The font data in `src/LanguageGlyphs.hpp` is a subset of [Noto Sans CJK Medium](https://github.com/notofonts/noto-cjk/blob/main/Sans/OTC/NotoSansCJK-Medium.ttc) under the [SIL Open Font License](LICENSE-Noto.txt). After editing `src/PanelText.hpp`, run `python3 firmware/tools/build_language_font.py /path/to/NotoSansCJK-Medium.ttc` from the repo root with Pillow installed. The generator checks the source file digest. Normal builds use the checked-in glyphs.

### Measurement units

Tap **Settings → Mount → Units** to switch the radius and leveling corrections between millimeters and inches. The screen saves the choice without changing the physical radius. On Bluetooth panel 1.3.4 or later, OpenAstro Control 0.3.16 or later matches these units to the iPhone once per connection. A manual change lasts until the next phone connection. Standalone screens retain the manual choice.

Measure horizontally from the tripod center to one foot. In **Settings → Mount → Tripod radius**, use the large or small steps to adjust the value. TO MM and TO IN convert the same length. SAVE stores the radius and unit on the screen. CANCEL discards edits. Only the displayed leg correction changes. Motor calibration, tilt angles and tracking are unaffected. Existing settings upgrade with a 19-inch default.

Screen sleep turns the backlight off and suspends drawing while touch polling and the mount link continue. The tracking timer starts when tracking begins or after the last touch, whichever is later. It applies even when regular sleep is Never. Tapping a dark screen only wakes it. Release and tap again to operate a control. A dimmed screen still accepts STOP directly.

About shows the panel version, mount firmware version reported over I²C, link status, GPS reception and level data availability. The standalone demo identifies its simulated connection here.

## GPS and local time

The **oaetouch** mount uses an [offline boundary map and IANA rules](../tools/README.md). No manual offset buttons are needed. The panel shows an abbreviation and UTC offset, for example PST UTC Offset -8 or CEST UTC Offset +2. Some zones use numeric names and show only their offset. UTC ONLY means a zone could not be resolved. Check the offset near borders. The map uses simplified boundaries from Timezone Boundary Builder and OpenStreetMap contributors under [ODbL 1.0](../tools/ODbL-1.0.txt).

- Automatic sync runs once per boot with fresh position, date and UTC while idle. It waits during motion or tracking. Read-only USB polling and firmware trial confirmation leave automatic sync enabled, even under continuous polling. SET HOME or desktop control commands (including setting the time, location or slew rate) prevent automatic changes for the rest of that boot. Use manual sync after desktop control stops if needed. Loss and reacquisition leave an existing setup alone.
- Query `:XLGY#` on the mount USB connection for the panel's clock sync state. `ARMED` means automatic sync can run once a fresh fix is available and the mount is idle. `SYNCED` means the panel firmware already applied GPS time this boot. `HOME` and `DESKTOP` indicate a protected reference or a desktop control command. This query does not set the clock.
- The panel recalculates civil time from UTC across DST transitions even without a continuing fix. To preserve the pointing reference, the mount keeps the whole-hour offset used at sync until the next sync or desktop change. In fractional-offset regions the mount uses UTC internally and the screen displays the local minutes. The external XIAO configuration is unchanged.
- Build both ends from the same revision. Protocol 0xB3 carries three slew rates and a mount version report. Earlier touchscreen builds cannot talk to this version. The USB-only demonstration simulates the mount without an external link.

## Motion and communication checks

The C3 preloads its reply in the I²C transmit buffer when a valid status packet arrives. It uses a checked UI sample from the immediately preceding poll. A first poll, a skipped poll or a UI sample older than 130 ms cannot renew motion. The first exchange after startup can therefore count as invalid. After reconnecting, check that the current reply count rises across two readings with the display idle. A stable electrical error count alone does not confirm two-way communication.

The mount polls every 50 ms and allows up to 90 ms for a reply. It sends a status packet, waits briefly with the sensor bus quiet and reads exactly one reply. A failed exchange waits for a fresh poll. The final three fields of the updated `:XLGD#` response count current, stale and invalid replies, respectively. The read-only `:XLGP#` query reports P1, cumulative write and read failures, then the latest and previous read. Each read includes the expected token, elapsed microseconds, bus result (0 for success) and ten raw bytes in hex. A failed transfer may contain partial data.

Each exchange uses a 31-byte status and a 10-byte response with a version tag, checksum and echoed poll token. A new gesture requires an idle exchange. The panel never sends arbitrary serial command strings. Held slews renew a short target relative to the actual step count. Slow and Medium request 6 and 20 RA/DEC steps. Fast (coarse) ramps toward the OATControl level 5 axis limit using a rolling target that includes braking distance. Allow room for deceleration after release. ALT/AZ still use 2, 5 or 10 steps. The speed change runs on the mount. The preloaded reply change requires a direct USB update of the C3. Actual speed depends on acceleration and polling. These settings do not change desktop speeds or axis calibration. The mount requests a stop after 220 ms without renewal or 10 seconds of uninterrupted hold. Release and press again to continue. This timeout runs in the main loop. It is not a guaranteed physical stopping time. Accepted Go Home and Park moves can continue after display loss.

Run the host simulation from the repository root.

```sh
c++ -std=c++11 -Wall -Wextra -Werror tests/touch.cpp -o /tmp/touch-test
/tmp/touch-test
```

Before using a payload, test with the head supported and motor power isolated. Verify GPS and tilt, button alignment, a reboot of each board, USB priority and loss of the link. Use a logic analyzer on STEP/DIR to verify release, STOP and watchdog behavior. Then test unloaded with clear travel, one axis at a time, using short holds. Check that a small RA/DEC slew followed by GO HOME returns to physical witness marks with tracking off. Follow the [9:1 altitude calibration guide](../../docs/calibration.md) before enabling automatic corrections.

## Optional iPhone setup over Bluetooth

The **OpenAstroWedgePA** Bluetooth Low Energy peripheral runs on the C3 touchscreen. The mount uses P1 only. The phone environments use protocol 0xB4 with a 30-byte reply. Both boards must run matching phone builds. Existing 0xB3 builds remain available without Bluetooth.

| Update path | OAE V1 | Right C3 | Left C3 |
| --- | --- | --- | --- |
| Direct USB | oaetouch_phone | phone | phone_left |
| Signed updates with existing board keys | oaetouch_phone_paired | phone_ota | phone_left_ota |

For direct USB, use the flashing steps above with the matching environment names. **Preserve the signed update service on paired hardware.** Use the [signed update procedure](../uploader/C3.md) and existing key files for those boards. Plan for a temporary loss of screen communication while switching protocols. Both signed builds and real hardware operation need bench validation.

1. With motor power disconnected, open **Settings → Bluetooth → Pair phone** on the connected C3. The screen stays awake and shows a six-digit PIN for five minutes. Cancel or leave the Bluetooth page to close pairing early. This page also shows connection status and the number of saved phones.
2. Tap **Find a screen** in OpenAstro Control and choose **OpenAstroWedgePA**. Enter the displayed PIN if iOS asks. Only accept pairing on your own screen.
3. Open **Control**. The app refreshes mount status automatically. Check the mount is stationary and clear before operating. Tap a direction for a short slew or keep pressing to continue slewing. Tap Go home to return to the mount’s zero. Tap Park once to stop tracking and park. Use Set home only to redefine zero. STOP is immediate and ends tracking as well as motion. The C3's local motor pages work independently.
4. **Site & time** gives a live GPS fix priority. Phone time is offered when unset or over 30 seconds off. Compare a fresh phone position with the saved site. A missing site or difference over 2 km enables site correction. Mode 3 updates only the site and civil display rule while preserving the mount clock and offset. It requires the updated mount build. A combined correction sets the site, UTC and local rule. Time-only correction leaves automatic GPS acquisition armed if it was armed before.
5. **Settings** writes the six original screen preferences. In OpenAstro Control 0.3.11, **Level → Tripod radius** also reads and writes the screen preference on panel 1.3.3. The screen is authoritative. Older screens retain the fixed radius. A saved phone can connect from any page while the mount link is live. Display sleep and page changes preserve the connection. Firmware updates and loss of the mount link disconnect the phone. Select the screen again in the app after a restart. Keep a physical stop available. A home return can continue after disconnect. Verify the clock, site and direction signs before use.

BLE v2 uses the same service with an extended report. Use app 0.3.1 or newer and update both boards for Go home and Park without a prior Set home. Tracking blocks slewing, home, calibration and setup writes. Stop, Stop tracking and Park can terminate tracking. Movement, guiding, a home reference and desktop control inhibit phone sync. A desktop control command can reserve the rest of the boot session. Bench validation of the new controls is pending.

### Bluetooth tripod radius

When the top six bits of the 32-bit options word at status offset 48 are 0x15, bits 10–25 contain a 16-bit radius field. Bits 0–14 of that field encode 1–32767 tenths of a millimeter. Bit 15 selects millimeters when set, inches otherwise. The six existing settings retain bits 0–9 of the options word. For a write, use preference mode 70 with this field little-endian at bytes 6–7 and zero all remaining payload bytes. Check the preference acknowledgement and result at 61–62 and read back the setting. This stays on the screen and requires no mount update.

Bit 7 of status byte 23 advertises unit-only writes. The lower four bits still indicate received telemetry pages. When supported, preference mode 71 takes 0 (Imperial) or 1 (Metric) at byte 6 with remaining payload bytes zero. It changes only the unit flag, preserves the stored radius and leaves the backlight and tracking state alone. Use the same preference acknowledgement as mode 70. Skip automatic writes if the flag already matches or the capability is absent.

Bluetooth panel 1.4.0 adds an optional authenticated read/notify characteristic `94db7a03-eb23-440c-a312-32af1aca3600`. Read and subscribe after pairing. Its single byte is the language ID. In order from 0 to 13 these are English, Spanish, French, German, Italian, Portuguese, Dutch, Polish, Russian, Turkish, Japanese, Simplified Chinese, Traditional Chinese and Korean. Ignore unknown IDs. For an explicit selection on Bluetooth v2, use preference mode 72 on the existing write characteristic with the chosen ID at byte 6 and zero bytes 7–19. Use a fresh challenge and check bytes 61–62 as for mode 70. Read back the saved ID after acknowledgement when the read characteristic is available. If a bonded phone has a cached service list without the new characteristic, the preference write still works on panel 1.4.0. Older panels may ignore the write. Never report a change as saved without a matching success acknowledgement. The status packet stays unchanged.

## Bluetooth Park for app developers

Use the paired phone builds on both controllers. The BLE v2 status report stays 64 bytes and the existing 20-byte control write stays unchanged. The main controller is the authority on parking.

* Read byte 63 (zero-based) of each fresh report. Values are 0 for unknown, stale or unsupported, 1 for no confirmed park, 2 for parking, and 3 for completed park. Other values are reserved. Discard the last status on disconnect. The C3 refreshes this field from every fourth mount poll. A changed acknowledgment can briefly invalidate it.
* Offer Park when status is 1 and neither movement nor remote control is active (bits 5 and 7). Bit 4 records an explicit Set home for synchronization protection. Neither Park nor Go home requires bit 4. Go home (35) still requires tracking off on the phone. Tracking (bit 6) is allowed. The iPhone app uses a single tap for Park. The physical touchscreen uses a two-second hold. Send mode 36 (0x24), a fresh command ID different from the current acknowledgment, the latest little-endian 32-bit poll token, and fourteen zero bytes. Send once. Never retry a motion command automatically.
* Wait for the matching acknowledgment in byte 6 and check the result in byte 7. Result 0 means accepted. Wait for fresh status 3 to indicate completion. A short park may finish between phone polls. Keep STOP (33) available throughout. Losing the phone connection does not cancel parking.
* Park stops tracking and uses the native return-home and parking-offset sequence. The completion indication comes from the controller step counts and cannot detect a mechanical slip. Power-up, ordinary idle and an interrupted park are not proof of parking. Starting tracking (37) clears completion. ASCOM maintains its own park flag.
