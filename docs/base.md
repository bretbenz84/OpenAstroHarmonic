# Base, electronics and pivot

## Screen orientation

Look from the rear thrust block toward the curved motor cover. Use [common](../stl/common) plus either [left](../stl/left) (+Y) or [right](../stl/right) (−Y). Use matching parts 028 and 037. If fitting the separate LCD with XIAO, choose carrier 200 from the same side. The [altitude guide](altitude.md) covers the seven unnumbered prints in the common folder.

For the preferred [ESP32-C3 touchscreen](../firmware/touch/README.md), use the [outside-loading 028 and fit sample](../stl/optional/touch/README.md). Skip carrier 200. For the separate LCD, select the [XIAO firmware for your printed screen side](../firmware/README.md#choose-the-screen-side). The instructions below describe the original right-hand assembly. For the left-hand assembly, apply the [left-side installation notes](left.md) as you go. The GPS cover, GPS carrier, tripod saddle and yoke are interchangeable.

| IDs | Printed parts | Installation |
| --- | --- | --- |
| 028, 215 | Electronics housing and tripod saddle | Print the housing floor down and saddle wide mating face down. Join before installing electronics. |
| 037 | Lid and azimuth bearing bridge | Print face down. Clear the recessed screw seats and wire passages. |
| 046 | Guided AZ slider | Fit the M5 insert, linear bearing and smooth output pin. |
| 051, 056 | Inner-race pedestal and two-bolt hub | These support and retain the F6006 inner race. |
| 164, 183 | Outer and inner locating rings | Dry-fit both against the lower 51111 washer. |
| 214 | Upper washer catch | Print flat face down. Verify cage clearance and locking before loading. |
| 079, 081 | East and west pivot washers | Use one on each side of the altitude cradle. |
| 011, 150 | Antenna cover and GPS carrier | Use unfilled plastic. Print the cap face down and the carrier flat back down. |
| 175, 177 | USB frame and optional blank | Fit the frame inside and the removable blank outside. |
| 200 | Display carrier | Check the screen, header and cable clearances before tightening. |

**Service access.** Print 028 and 037 as a matched pair for your screen side. Use the bottom-entry saddle 215 with the matching bottom-entry housing. The four remaining top screws are M4 × 16. Two screws enter from below outside the saddle.

- With the lid off, slide a standard M3 hex nut (5.5 mm across flats, 2.4 mm thick) into the lower slot of the GPS post from the USB and power end (+X). Use tweezers and seat the nut against the stop. The slot is 5.85 mm wide and 2.85 mm high. Check alignment through the screw hole before assembly. The upper side slot accepts the separate GPS cover nut.
- Fit an M3 × 16 socket screw from below the GPS corner with a 2.5 mm hex key. Fit an M4 × 8 from below the AZ motor into the printed pilot with a 3 mm hex key. Check screw length and dry-fit both before installing electronics.
- For service, disconnect power, unload the mount and take it off the tripod. Leave the saddle attached. Support the upper assembly, remove both underside screws and the four top screws, then lift the lid and yoke together. Watch the loose nut, antenna coax and motor leads. Unplug the leads as needed.

**Lid 037 wiring clearance.** On both versions the five underside ribs now project 3.6 mm below the lid across their outer runs, giving wires 3.4 mm more clearance. The ribs slope back to 7 mm at the central hub. Keep wires away from the hub, screw posts and moving AZ slider. Check that the lid seats flat without screw pressure before tightening.

## Tripod and housing

1. Test the saddle against the tripod. The interface assumes a Ø112 mm recess inside a Ø126 mm rim, a 0.5 mm step, a Ø64.7 × 4.4 mm shoulder and a Ø28.8 × 23.5 mm stem. Check both mating lands for rocking.
2. Insert the M12 tripod nut from above before closing the seam. The measured nut is 18.75 mm across flats and 9.85 mm high. Check drawbolt engagement and clearance for up to 7 mm projection above the rim.
3. Use housing 028 and saddle 215 from the same revision. Fit six M4 nuts (7 mm across flats × 3.2 mm) into the 7.4 mm hex pockets inside the empty housing. Fit the optional Ø5 × 7 locating pins, one in the slotted socket.
4. Start six M4 × 8 socket screws **from below the saddle** with a 3 mm hex key. Snug evenly. Check that all Ø7 × 4 heads sit below the tripod pad (0.40 mm nominal recess). Verify full nut engagement and clearance below the electronics floor. The tips extend just 0.15 mm beyond the nuts in CAD.
5. With screws seated, optionally tack the outer edges of each nut to the pocket with hot glue. Keep it below the floor and away from threads, bearing faces and the left-hand MPU6050 recess. Once cool, test removal and refitting before installing electronics. Check for spinning or loose nuts and rocking on the tripod.

**Removing the saddle with the enclosure closed.** Unload, disconnect power and support the mount. Release the center drawbolt and lift the assembly off the tripod to expose the six screws. Support both halves, remove the screws from below and catch the M12 nut and pins when separating. Leave the lid screws in place.

## Screen blank

For a build without a display, use one [screen blank](../stl/optional/screen-blank.stl) in place of the display, carrier 200, XIAO, packing and two M3 × 25 screws. Both standard housings take the same part. The touchscreen housings have larger openings.

1. Print at 100% as supplied, wide back on the bed. The front face points up. No supports are needed.
2. With power disconnected and the lid off, dry-fit from inside housing 028 before installing electronics. Push the smaller Ø33 mm face outward until the Ø35.8 mm flange rests against the internal shoulder. The front should sit flush with the outside wall, leaving the housing bevel visible. Check for first-layer flare if it binds.
3. Hold the blank in place. Bridge its back edge to the inside wall with two small dabs of electronics-safe neutral-cure silicone on opposite sides. Keep silicone out of the visible seam. Let it cure fully before installing the electronics.

## Electronics

- Install the MPU6050 with two M2 screws before the main board. The hole spacing is 16.2 mm. Fit the OpenAstroExplorer V1.0 board with three M3 screws before adding its 30-pin ESP32 and four driver modules (two TMC2209 and two A4988). Verify standoff depths.
- Feed the wired power jack through from outside. The panel hole is Ø7.25 mm (Ø7.65 mm on the [lowered left touchscreen housing](../stl/optional/touch/README.md)). The internal nut is 11 mm across flats × 1.9 mm thick. Check solder clearance. Seat the USB frame around the board connector.
- For the XIAO option, fit the Ø35.3 mm display glass and Ø38.01 mm board from inside, with the tab to the right. Allow for the 8.2 mm headers and the XIAO SAMD21 with USB down. The carrier uses two M3 × 25 screws. Protect the display flex and avoid pressing on the chips.
- For the ATGM336H, follow the [GPS installation guide](../stl/optional/ATGM336H/README.md). For the NEO-6M, mount the 36.56 × 25.95 mm GPS board on the inward face of 150 with four M3 × 8 screws and four rear nuts. Direct the header inward at the antenna end. For either screen orientation, hand-start two M3 × 10 screws through the feet into the Ø2.6 mm blind holes in housing 028. The screws form threads directly in the plastic. Tighten just until seated. The feet need no nuts. Route the coax clear of the lid and moving parts. The antenna cover takes two M3 × 10 screws and nuts. Its roof over the patch is 0.60 mm thick. Keep pressure off the ceramic.
- Route the ALT motor lead through the lid toward the yoke. The harmonic drive harness exits at the case side and runs externally. Check cable travel before fitting the six lid screws.

## Azimuth drive

Use a 5 mm shaft motor, two M3 × 16 screws and nuts, a Ø14 × 22 mm coupler, M5 × 0.8 rod with 54.5 mm exposed, two F5-10M thrust bearings and two thin M5 nuts (2.7 mm modeled). Place the looser washer bores against the fixed bridge, with grooves facing the balls.

Slider 046 has a 6.3 mm pilot for a 10 mm long brass insert measuring 5.9 mm at the root and 6.99 mm over the knurls. Check your insert before installation. The linear bearing is Ø10 × 14 mm with a 5 mm bore. Slide in the Ø4.99 × 59.69 mm guide after setting the thrust bearings. The guide relies on friction in the printed seats. Check that it stays seated through the full AZ travel.

Use a Ø5 × 22 mm output pin, seated 9 mm with 13 mm exposed. The yoke track is 8.4 × 5.0 mm. Check free sliding on the cooled print throughout the intended ±8° azimuth range. The nominal slot has no extra width for shrinkage.

## Azimuth bearing stack

The upper 51111 washer pocket in the yoke is Ø78.95 mm and 4.90 mm deep. An ASA-CF print measured Ø77.60 mm from the original Ø78.35 mm CAD bore. With similar shrinkage, expect about Ø78.20 mm. Dry-fit the Ø78 mm washer and check for rocking before assembly. If your printer holds nominal dimensions, adjust `UPPER_SEAT_DIAMETER` in the yoke source for your fit.

1. Fit the two M5 hub nuts under the bridge before access closes. Dry-fit the locator rings and seat the wider-bore 51111 washer flat, groove up. Each washer is Ø78 × 4.74 mm. The lower bore is Ø57 mm. Keep adhesive off the race and flat contact land.
2. With the yoke inverted, fit the upper washer with the groove visible. Insert the four lugs of 214 and turn 40° clockwise viewed from underneath. Check that each reaches its stop without forcing it.
3. Check the catch against the real tapered cage through a full turn. The maximum measured cage diameter is 76.45 mm. Test at the seated washer-to-catch gap of about 0.46 mm. **Resolve cage rubbing and provide a positive means to prevent the catch rotating back out before loading.**
4. Assemble the cage and races with grooves facing the balls. Fit the F6006 into the upper washer. Its body is Ø55 mm, flange Ø58.25 mm and overall height 13 mm including a 3.25 mm flange. The 51111 stack is 16 mm tall.
5. Seat pedestal 051 and hub 056 against the inner race, using two M5 × 35 screws into the captive nuts. Check free rotation, end play, pin engagement and actual lid clearance before fitting the drive block. The target underside gap is approximately 0.5 mm.
