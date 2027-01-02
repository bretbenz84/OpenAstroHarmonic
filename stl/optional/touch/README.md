# Outside-mounted ESP32-2424S012C-I touchscreen

Choose one housing below and reuse lid 037 on the same side. Print the matching fit sample upright with the housing material and settings first. Dry-fit the [USB-C power pigtail and P1 lead](../../../firmware/touch/README.md#wiring) together before bonding the screen.

Both housings use the Ø37.70 mm bore. The original sample fit the display, but a full left housing printed tighter. Check the fit without forcing the glass. The USB cutout moves 0.85 mm toward the center, keeping its taper angle and tip width. The measured 1.17 mm end gap predicts 0.32 mm remaining. This last adjustment has been checked in CAD only.

## Lower opening option

The [lower left housing](028-left-touch-down-0.4mm.stl), [lower right housing](028-right-touch-down-0.4mm.stl) and [right-hand sample](touch-fit-down-0.4mm.stl) move the entire cutout down 0.40 mm to Z = 22.10 mm. The wall above the bore increases from 0.65 to 1.05 mm. The bore ends 0.20 mm above the pocket floor. Center the glass carefully before sticking it down. Its lower edge sits just 0.225 mm above the housing bottom and its upper edge overlaps the lid by 1.475 mm. Dry-fit this version before bonding.

Use the [left-hand USB and four-pin sample](touch-fit-left-4pin-down-0.4mm.stl) for the lowered left housing. This 69 × 14.5 mm section includes the full M4 lid post. A curved rib connects its upper and lower sections around the USB recess. Keep the USB port on your left when facing the glass. The existing left lid 037 and M4 × 16 screw still fit the CAD model.

The recess clears a modeled 11.3 mm long plug with an 8.6 mm square cross-section by 2.3 mm at the post and 3.2 mm at the screw tip. Check the actual plug, wire bend and printed post before bonding. The original-height housing lacks this recess.

The wire channel extends the existing interior floor pocket 6 mm toward USB, runs 4 mm inward from the inside wall and drops 3 mm below the floor surface. It clears the rounded pocket corner. The display wall and underside stay intact. Check the wire bend before bonding the glass.

The lowered left housing has a Ø7.65 mm power jack bore and Ø13.10 mm outer recess. Both diameters are 0.40 mm larger than the originals. The nut pocket and jack seat are unchanged. Print the [power jack fit sample](power-jack-fit-left.stl) upright as supplied to check the threaded barrel, nut and plug before printing the full base.

## Original height

**[Original-height fit sample](touch-fit.stl)** matches both housings by reflection. The numbered diameter trials, including `touch-fit-37.7mm.stl`, have the earlier, longer USB cutout.

This 50 × 8.5 × 41.5 mm section of housing 028 includes the floor relief and full 3.7 mm wall. It matches both sides by reflection. Print it upright as supplied, using the same material, supports and settings planned for the housing. Check the thin bridge above the opening for sag after removing supports.

Face the flat outside toward you with the foot on the bench. With USB to your left, slide the electronics straight through from outside. Check that the glass rests on the wall without rocking or pressure on the flex. If it binds, stop and check the round bore, USB corners and top of the opening separately. Check the connector and cable from behind before securing the glass. The original-height sample tests the panel opening only.

| Screen side | Substitute for 028 | Reuse | USB viewed from outside |
| --- | --- | --- | --- |
| Left | [028-left-touch.stl](028-left-touch.stl) | [Left lid 037](../../left/037-left-lid.stl) | Left |
| Right | [028-right-touch.stl](028-right-touch.stl) | [Right lid 037](../../right/037-bridge-face-down.stl) | Right |

Use the existing saddle 215. Omit XIAO carrier 200 and the screen blank. Both tabs point toward assembly +X. The Ø42.75 mm glass stays entirely outside. Its top overlaps the removable lid by 1.875 mm. Keep adhesive off the lid and test lid removal before final attachment. Both housings omit the two carrier posts and their pilot holes. Stick the glass to the fixed wall only after checking clearance and cable routing.

The bore center remains at X = 0, Z = 22.5 mm. The Ø36.70 mm board has 0.50 mm nominal radial clearance. The flat end of the USB cutout is 20.32 mm from center and the full opening spans 39.17 mm.

Run `python cad/touch_housing.py` from the repository root to regenerate STEP files in `build/` and print files in `build/stl/optional/touch/`.
