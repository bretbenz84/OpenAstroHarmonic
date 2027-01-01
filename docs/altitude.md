# Building the 9:1 altitude drive

The seven unnumbered files in [common](../stl/common) include the complete upper mechanism for the [matching base](base.md). Use the drive block and yoke together. The motor sits in a pocket in the yoke and the block slides sideways during installation.

## Choose the cradle

Use the [latitude table](../README.md#choose-one-latitude-cradle) to pick **one** cradle. The original `common/cradle.stl` is centered at 38.58°. Substitute the selected file from [latitude](../stl/latitude) for any other center. Keep the yoke, drive block, M12 pivot, barrel nut and six head screws.

| Cradle center | Suggested wall loops | Inspect in the sliced preview |
| --- | --- | --- |
| 38.58° original | 8 | Pivot seats and screw passages |
| 47°, 55° | 10 | Material around the angled screw passages |
| 19°, 26°, 32° | 12 | Transition from the reversed or raised head to the lever |
| 63°, 67° | 12 | Long driver passages near the lever and barrel pocket |

These are starting settings for a 0.4 mm nozzle. Inspect the layers for continuous material around the pivot and beneath all six screw heads. Narrow sections may fill solid before the requested wall count. Extra walls cannot restore missing material across a hole. Check that supports can be removed from all passages.

**19° only** — Point the rear thrust block toward the pole. The upper face is reversed and the lower lever stays in its usual position. Check ALT direction with a short manual move and reverse the controller setting relative to the forward versions. Recalibrate before automatic corrections.

The new cradles passed sampled CAD checks with the ZXS17 attached through ±5° ALT and ±95° RA. Additional checks included ±8° AZ with estimated tripod and counterweight geometry. The 26° version had about 4.8 mm minimum sampled clearance to the base, plugs and tripod with the bar and weight installed. Check that area especially at low ALT. Full legs, cables, optics and load deflection vary. Check the complete sweep by hand with the head supported, then test with a restrained dummy load. The new wall settings and load capacity are unverified.

## Print settings

Use ASA-CF for the load-bearing parts. Check bed contact, shrinkage, supported surfaces and bore sizes on the cooled prints.

| File | Print |
|---|---|
| yoke | As exported, upright, **6 walls, 50 %**, leave the right motor pocket support-free. Its two 45° slopes replace the flat bridge. Check the other cheek overhangs in the slicer preview |
| drive-block | As exported, flat side down, **8 walls, 100 %**. Check the hub recess, lower screw window and key tunnel for bridging. Keep supports out of the tool paths. |
| motor-service | Print all five pieces as oriented, solid with a small brim. Verify the cam socket and nut fit before assembly. |
| cover | As exported, open side down, 3 walls, 20 %, supports inside |
| One selected cradle | As exported, round face down, **[8, 10 or 12 walls by angle](#choose-the-cradle)**, 70% infill, supports on |
| rear-block | As exported, upright, 6 walls, 50 % |
| spacers | Print solid with a brim. Use two rings and keep one spare. |

## Hardware for one mount

| Quantity | Item | Fit to verify |
| --- | --- | --- |
| 1 | 28BYJ-48 geared stepper | 5 mm shaft projecting 9.5 mm, 35 mm ear spacing |
| 2 each | 16T and 48T 2GT pulleys | 5 mm bores. Small pulley Ø12.88 × 14. Large pulley Ø32.56 rim, 9.95 toothed end and Ø20 × 7 hub |
| 1 each | 142-2GT-6 and 122-2GT-6 closed belts | 2 mm pitch, 6 mm wide. The lengths are 142 and 122 mm, corresponding to **71 and 61 teeth** |
| 3 | 625ZZ bearings | 5 × 16 × 5 mm |
| 2 | Ø5 steel shafts | Middle shaft approximately 48.3 mm and screw-side stub 38 mm |
| 1 | 5 to 8 mm coupler | Ø14 × 22, screw centers 5 mm from ends |
| 1 each | M8 × 1.25 rod and barrel nut | Model uses 80 mm total rod length. Confirm engagement before cutting. Ø11.5 × 20 mm barrel nut in a nominal 11.7 mm pocket |
| 2 each | F8-16M thrust bearings and M8 nuts | Bearing stack measured 4.89 mm per side, nuts 6.62 mm thick |
| 2 | Flanged pivot bearings | 12 mm bore, 28 mm body, 30 mm flange, 8 mm overall including 2 mm flange |
| 1 set | M12 × 100 pivot bolt and nut | Ø18 × 12 head, 60 mm smooth shank. Nut measured 18.75 across flats × 9.85 |
| 6 | M5 head screws | Six holes on Ø27 circle. Check threaded depth on your harmonic drive |
| 2 + 4 | M4 drive-block and rear-block screws with nuts | Starting lengths 35 and 30 mm respectively. Confirm actual seat depth and clearance before tightening |
| 6 + 2 | M3 × 8 motor and bearing cap screws and M3 × 12 left and M3 × 16 right cover screws | Two M3 nuts at the motor. Tap both cover pilots M3 |

All dimensions are in millimeters. The belt path is motor 16T → 142 mm belt → middle 48T, then middle 16T → 122 mm belt → screw 48T. Part of the middle pulley remains exposed beneath the cradle. Keep wires clear.

## Middle shaft

If using the OpenAstroExplorer shaft, **take the 48T off, turn it around and refit it with its teeth facing the 16T's teeth.** The 16T's hub stays at the outer end.

| Measure from | To | Distance |
|---|---|---|
| Rod end beside the 48T | 48T hub end | 8.4 mm |
| Middle of the 48T teeth | Middle of the 16T teeth | 10.8 mm |
| Rod end beside the 16T | 16T hub end | 7.3 mm |

These assume the rod is 48.3 mm long and that the 16T's teeth are centered 9.8 mm from its hub end. Both came from a photo, so **measure them first**. If the 16T differs, move the pulley until the belt runs straight.

## Before installing the drive

1. Remove the telescope. If replacing an installed yoke, remove the cradle, rear block and motor, then remove the two M5 hub screws. Retain the bearing stack in order. Install the yoke and verify [bearing retention](base.md#azimuth-bearing-stack) before the drive block obstructs access.
2. On the bench, test the greased barrel nut and rod. Fit the harmonic drive to the cradle with six M5 screws while the pivot is out. If servicing with both thrust nuts locked, disconnect the coupler and free the rear block. Rock the block and rod together about the barrel to reach the lowest screw. Keep the cartridge unloaded.
3. Fit an F8-16M on each side of the rear block. The looser washer bore goes against the block and the tighter bore against the nut. Both grooves face the balls. Transferring to a new block requires removing the outer nut. Set the nuts for free rotation without end play and secure them.

## Drive block and belts

Use the 60 mm drop yoke and the two-screw cover with 38 mm screw spacing. Use the fixed Ø16 drive block with its matching caps and wide nut holders from **motor-service.stl**. Facing the cover, fit **M3 × 12 on the left and M3 × 16 on the right**. The longer screw can hit the pulley on the left.

The reinforced shoulder has a 51.3° ramp. Keep supports off the ledge and check the short bridges inside the horizontal openings. The cam bore is Ø4.90 mm. Print the [optional socket sample](../stl/optional/cam-test.stl) as oriented with the same settings as the block. Check the cooled sample with the Ø4.90 mm pin. It should stay seated facing down, turn with light drag and pull free by hand. Do not force it.

The two nut holders are identical and fit 180° apart. Press a standard M3 nut (5.5 mm across flats, 2.4 mm thick) past the small grip ribs in each pocket. Verify that the nut sits slightly proud so it bears directly against the motor ear. The curved wings follow the motor housing. Check that the holders stay on the nuts without glue and move with the motor.

Dry-fit the bearings without belts. Use only the axial spacers. Omit all curved shims. The low cap feet have 0.10 mm of clamping allowance. Stop if a bearing rocks or binds.

### Install on the bench

1. Disconnect power, remove the payload and support the head. Check the two key passages, lower loading window and cam socket for stray print material. Tap the Ø2.6 mm cap pilots M3 × 0.5 with a bottoming tap. The three low pads have 4.47 mm of pilot depth and accept 3.47 mm of screw. The raised rear pad has 5.72 mm of depth and accepts 4.72 mm. Check the actual lengths before tapping. Tap both Ø2.6 mm cover pilots M3 × 0.5 before installing the pulley. Use a bottoming tap for 6 mm of full thread on the left (7.85 mm pilot depth) and 10 mm on the right (12 mm pilot depth). Keep chips out of the drive.
2. Fit the motor 16T hub toward the motor, 3 mm from the mounting face. Seat its set screw against the shaft flat. Orient the block with the cover end facing you. Feed the lower M3 × 8 horizontally through the window in the underside, thread pointing toward the motor. Slide it back into the slot. Insert the upper screw from the front. Both sockets face the cover.
3. Fit the motor from the rear. Slide it to the outer slot end for lower keeper access. Put one standard M3 nut in each keeper, open face against the back of the motor ear, curved relief against the motor can. Engage the screws without tightening fully. Slide the motor toward the middle shaft. Test both keys on the bench before installing the block.
4. Press the screw-side 625ZZ into its seat from the pulley cavity. Loop the 122 mm belt around the screw 48T, hub toward the coupler. Lower the pulley **from above** with the belt loop pointing up. The continuous side rail runs from the rear leg to the front M4 pad. Its curved relief clears the pulley, but the old side entry is closed. Feed the coupler axially from the rear.
5. Fit a spacer and a 625ZZ on each end of the middle shaft. Use the bare saddles. Loop the 142 mm belt around the motor 16T. Lower the middle shaft into the seats with the 142 around the middle 48T and the 122 around the middle 16T.
6. Feed the 38 mm stub from the front. Align and secure the screw pulley and coupler. Check the screw belt first. Stop if the belt prevents either bearing seating or remains loose with both seated. Confirm that both bearings sit fully down.
7. Fit the longer offset cap by the motor and the tapered cap at the cover end, with the low edge toward the cover. Use two M3 × 8 screws per cap. Seat the raised rear foot and snug the screws evenly until the outer rings are held. Leave the 0.10 mm allowance at the low feet. Check free rotation and stop if the caps bind. Both coupler screws remain accessible between the brace and the moving parts with the shaft indexed for access.
8. Tuck the lead into its groove. Keep the motor **inward** for installation so the upper keeper clears the yoke. Hold the slack belt in position. Lower the block 5.55 mm left of its installed position, slide right, and fit the two original M4 foot bolts. Set first-stage tension after seating the block. Seat the M3 × 12 left and M3 × 16 right screws gently in the tapped plastic, facing the cover. Check that the left screw tip clears the pulley through a full rotation before reinstalling the head.

### Adjust the motor belt with the cover removed

1. Disconnect power, unload the telescope and support the head independently. Remove the two cover screws and slide the cover forward. Leave the yoke and bearing caps installed.
2. Insert a straight 2.5 mm hex key parallel to the motor shaft for the lower screw. Use a slim 2.5 mm ball-end key rated for at least 21° off-axis toward the motor-side cheek for the upper screw. Loosen each only enough to slide, starting at a quarter turn. Keep both nuts engaged.
3. Put the removable cam on a 3 mm hex key. Looking in from the cover, point the thick side up and left, away from the upper screw. Insert its small round pin into the recess beside that screw. Turn counterclockwise in small increments to take up slack. The eccentric pushes the upper screw head along the slot. It cannot pull the lower screw along independently. Check that both ears slide together and the motor stays square. Stop when snug. Never force the cam against the slot end.
4. Hold the cam while snugging the lower screw. Back the cam off, withdraw it in its starting orientation and tighten the upper screw. Recheck both clamps and belt alignment. The screws hold the setting. **Remove the tool before operating the drive.**
5. Check free travel with the drive unloaded, replace the cover and test slow reversals before adding load. Stop if teeth skip or the shaft lifts. The slots allow 2.8 mm of travel. Use only enough to take up slack.

## Final assembly

1. Slide the barrel nut into the cradle through the open end of the transverse bore (negative Y) until it meets the stop. Align its thread with the screw line, 8.1 mm off center.
2. Seat both pivot bearings with the flanges facing out. Slide washers 079 and 081 in from behind with their narrow faces against the inner races. Install the M12 pivot and check that the cradle tilts without binding.
3. Hold the rear block square. Turn the rod through the barrel nut until it enters the coupler and the block seats. Install the four M4 screws. Tighten the rear coupler screw with a short hex key.
4. Check free motion by hand throughout the intended range, then slide the cover on from the front. Check its clearance again before [calibrating](calibration.md).
