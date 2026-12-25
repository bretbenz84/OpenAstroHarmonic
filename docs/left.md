# Draft 28 · Left-hand screen prototype

Here **left** means the alternate +Y screen wall, opposite the original −Y wall. The USB and power connectors remain on +X. The antenna corner moves from +X/+Y to +X/−Y. The screen center stays at X = 0 and Z = 22.5 mm.

## Print selection

Use the [common files](../stl/common) with these three [left-side parts](../stl/left). Do not mix the two lid and housing patterns.

| Original ID | Left-hand file | Bed face |
| --- | --- | --- |
| 028 | 028-left-electronics-housing.stl | Bottom floor |
| 037 | 037-left-lid.stl | Top face |
| 200 | 200-left-display-carrier.stl | Flat upper face |

Each STL is already oriented. The yoke, cradle, belt drive, AZ mechanism, bearing rings and saddle are unchanged. The new lid moves the antenna cutout and mounting holes while retaining the bearing interface. Use the same screws. The port positions and panel hardware are unchanged. The new housing omits the molded connector lettering and has a wider recessed clearance around the power plug.

**Service access.** Use the revised 028 housing and 037 lid as a matched pair. The two tapered extensions move one M4 × 16 screw beside the GPS cover and one beside the AZ motor wire slot. All six lid screws remain the same size. Earlier lids and housings have a different screw pattern.

To open the housing, remove the payload and counterweight, disconnect power and support the upper assembly. With the AZ adjustment centered, use a short 3 mm hex key from above. Leave the two GPS cover screws in place. Lift the lid, yoke and head straight up together, stopping to unplug the motor leads if needed. Keep the antenna seated in the housing and avoid pulling the coax. Verify clearance on the printed parts before relying on this procedure.

## Assembly differences

1. Dry-fit the saddle and install its six screws first. Install the MPU6050 in the new floor pocket before the OAE board. Its headers point inward. The module is turned 180° about the vertical axis. Check sensor axis signs in your leveling software.
2. Keep the OAE V1 board and power jack in their original positions. The modeled elbow has 0.65 mm minimum clearance to the shell. Check the actual plug body and soldered leads.
3. Turn existing carrier 150 around its vertical axis. Flip the receiver board around its horizontal long axis so the components face inward, the four-pin end stays toward +X and the coax socket is high. Attach the receiver before securing the carrier. Rotate cover 011 a quarter turn. Reuse the original antenna, facing skyward. Confirm the actual coax reaches with gentle bends and without tension before tightening.
4. Turn the round screen over about its horizontal diameter so its glass faces +Y and the tab stays toward +X. Lower the screen about 2.4 mm inboard of its seated position and slide it out into the opening. Install the new display carrier and XIAO with USB down. The XIAO sits 1.55 mm closer to the screen. The nominal pad gaps are 1.59 mm opposite the header and 0.64 mm toward the header. Check actual pad compression and display orientation.
5. Test the lid and motor together before tightening. Check the actual cooled print for rubbing. Verify free movement and the existing bearing retention before applying load.

## Scope of verification

The three exported meshes were checked for paired, oppositely oriented edges and positive volume. The saddle mating surface and central lid bearing region matched the existing CAD. Component intersections and sampled installation positions were checked, including the OAE reference components, driver envelopes, jack, receiver, display and motor. The trial coax centerline is 57.1 mm versus 67.3 mm in the original layout, using a 2.1 mm diameter envelope. This is a routing comparison. It does not establish minimum bend radius, actual connector orientation, cable slack, print shrinkage or loaded performance.
