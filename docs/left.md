# Left-hand screen assembly

Here **left** means the alternate +Y screen wall, opposite the original −Y wall. The USB and power connectors remain on +X. The antenna corner moves from +X/+Y to +X/−Y. The screen center stays at X = 0 and Z = 22.5 mm.

## Print selection

For the touchscreen, substitute [028-left-touch](../stl/optional/touch/README.md) and omit 200. For the original LCD, use the [common files](../stl/common) with these three [left-side parts](../stl/left). Keep the lid and housing together. For a build without a display, replace 200 with the [screen blank](base.md#screen-blank) and skip step 4 below.

| Original ID | Left-hand file | Bed face |
| --- | --- | --- |
| 028 | 028-left-electronics-housing.stl | Bottom floor |
| 037 | 037-left-lid.stl | Top face |
| 200 | 200-left-display-carrier.stl | Flat upper face |

Each STL is already oriented. The yoke, cradle, belt drive, AZ mechanism, bearing rings and saddle are unchanged. The new lid moves the antenna cutout and mounting holes while retaining the bearing interface. The port positions and panel hardware are unchanged. The new housing omits the molded connector lettering and has a wider recessed clearance around the power plug.

**Service access.** Print 028 and 037 as a matched pair for your screen side. Use the bottom-entry saddle 215 with the matching bottom-entry housing. The four remaining top screws are M4 × 16. Two screws enter from below outside the saddle.

- With the lid off, slide a standard M3 hex nut (5.5 mm across flats, 2.4 mm thick) into the lower slot of the GPS post from the USB and power end (+X). Use tweezers and seat the nut against the stop. The slot is 5.85 mm wide and 2.85 mm high. Check alignment through the screw hole before assembly. The upper side slot accepts the separate GPS cover nut.
- Fit an M3 × 16 socket screw from below the GPS corner with a 2.5 mm hex key. Fit an M4 × 8 from below the AZ motor into the printed pilot with a 3 mm hex key. Check screw length and dry-fit both before installing electronics.
- For service, disconnect power, unload the mount and take it off the tripod. Leave the saddle attached. Support the upper assembly, remove both underside screws and the four top screws, then lift the lid and yoke together. Watch the loose nut, antenna coax and motor leads. Unplug the leads as needed.

## Assembly differences

1. Follow the [saddle assembly steps](base.md#tripod-and-housing) first. Keep glue away from the adjacent MPU6050 pocket. Install the MPU6050 in the new floor pocket before the OAE board. Its headers point inward. The module is turned 180° about the vertical axis. Select [touch_left](../firmware/touch/README.md#left-hand-screen) or the [left XIAO firmware](../firmware/README.md#choose-the-screen-side) for this sensor orientation.
2. Keep the OAE V1 board and power jack in their original positions. The modeled elbow has 0.65 mm minimum clearance to the shell. Check the actual plug body and soldered leads.
3. For the ATGM336H, follow the [GPS installation guide](../stl/optional/ATGM336H/README.md). For the NEO-6M, turn existing carrier 150 around its vertical axis. Flip the receiver board around its horizontal long axis so the components face inward, the four-pin end stays toward +X and the coax socket is high. Attach the receiver before securing the carrier. Hand-tighten two M3 × 10 screws through its feet into the Ø2.6 mm pilot holes in 028. No nuts are needed at the feet. Rotate cover 011 a quarter turn. Reuse the original antenna, facing skyward. Confirm the actual coax reaches with gentle bends and without tension before tightening.
4. For the ESP32-C3 touchscreen, insert the board from outside with USB pointing left as you face the glass. Check cable clearance. For the XIAO assembly, turn the round screen over about its horizontal diameter so its glass faces +Y and the tab stays toward +X. Lower the screen about 2.4 mm inboard of its seated position and slide it out into the opening. Install the new display carrier and XIAO with USB down. The XIAO sits 1.55 mm closer to the screen. The nominal pad gaps are 1.59 mm opposite the header and 0.64 mm toward the header. Check actual pad compression and display orientation.
5. Test the lid and motor together before tightening. Check the actual cooled print for rubbing. Verify free movement and the existing bearing retention before applying load.
