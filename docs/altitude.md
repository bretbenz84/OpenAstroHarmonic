# Building the 9:1 altitude drive

The six unnumbered files in [common](../stl/common) include the complete upper mechanism for the [matching base](base.md). Use the drive block and yoke together. The motor sits in a pocket in the yoke and the block slides sideways during installation.

## Print settings

These are prototype slicer settings. Check bed contact, shrinkage, supported surfaces and bore sizes on the cooled prints.

| File | Print |
|---|---|
| yoke | As exported, upright, **6 walls, 50 %**, inspect the cheek and pocket overhangs in your slicer |
| drive-block | As exported, flat side down, **8 walls, 100 %**. No supports on the outside. The 1.5 mm deep recess underneath, over the azimuth hub, still needs a thin patch |
| cover | As exported, open side down, 3 walls, 20 %, supports inside |
| cradle | As exported, round face down, 8 walls, 70 %, supports on |
| rear-block | As exported, upright, 6 walls, 50 % |
| shims-and-spacers | As exported, solid, with a brim. Curved shims in pairs, from thinnest to thickest at increasing X, 0.6, 0.8, 1.0, 1.2 and 1.4 mm, and three spacer rings (two used) |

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
| 2 + 2 | M3 × 8 motor screws and M3 × 16 cover screws | Three M3 nuts total. One cover hole is tapped |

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

1. Remove the telescope. For an upgrade, remove the cradle, rear block and motor, then remove the two M5 hub screws. Retain the bearing stack in order. Install the yoke and verify [bearing retention](base.md#azimuth-bearing-stack) before the drive block obstructs access.
2. On the bench, test the greased barrel nut and rod. Fit the harmonic drive to the cradle with six M5 screws while the pivot is out. If servicing with both thrust nuts locked, disconnect the coupler and free the rear block. Rock the block and rod together about the barrel to reach the lowest screw. Keep the cartridge unloaded.
3. Fit an F8-16M on each side of the rear block. The looser washer bore goes against the block and the tighter bore against the nut. Both grooves face the balls. Transferring to a new block requires removing the outer nut. Set the nuts for free rotation without end play and secure them.

## Drive block and belts

1. Fix a 16T to the motor shaft, hub toward the motor, 3 mm from the motor's mounting face. Tighten its screw onto the flat. You can't reach it later.
2. Put an M3 nut in the upper slot from the front, and slide the other up the slanted slot from underneath. Fit the motor from behind with the M3x8 screws, loose. Slide it toward the middle shaft.
3. Push a 625ZZ into the screw bearing seat from the pulley slot. Loop the 122 belt over a 48T, **hub toward the coupler**, and slide the pulley in from the left. Leave the belt hanging out of the top.
4. On the middle shaft, put a spacer ring and then a 625ZZ on each end. Lay a 1.0 mm curved shim in the round floor of each open bearing seat. Use matching curved shims.
5. Loop the 142 belt over the motor's 16T. Lower the middle shaft in from above, with the 142 round its 48T and the 122 round its 16T. The belts hold it down in its seats.
6. Set the coupler in place and push the 38 mm rod in from the front. Tighten the screw 48T with its teeth in line with the middle 16T, then the front coupler screw.
7. To adjust **screw belt tension**, change both shims together. Thicker is tighter.
8. To adjust **motor belt tension**, slide the motor away from the middle shaft and tighten its screws. Just snug is enough. Excess tension strains the block.
9. Turn the motor pulley by hand. Both belts should run straight without climbing a rim.
10. Put the third M3 nut in its pocket. Lay the motor wires flat in the groove underneath.
11. Lower the block into the yoke 5.55 mm left of its place, then slide it right until the two M4 holes line up. Fit the screws. The left cover screw threads into the plastic, so tap that hole M3.

## Final assembly

1. Slide the barrel nut into the cradle through the open end of the transverse bore (negative Y) until it meets the stop. Align its thread with the screw line, 8.1 mm off center.
2. Seat both pivot bearings with the flanges facing out. Slide washers 079 and 081 in from behind with their narrow faces against the inner races. Install the M12 pivot and check that the cradle tilts without binding.
3. Hold the rear block square. Turn the rod through the barrel nut until it enters the coupler and the block seats. Install the four M4 screws. Tighten the rear coupler screw with a short hex key.
4. Check free motion by hand throughout the intended range, then slide the cover on from the front. Check its clearance again before [calibrating](validation.md).
