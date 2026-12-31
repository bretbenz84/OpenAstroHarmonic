# DORHEA ATGM336H GPS installation

Replace both common GPS prints with the files below. Keep housing 028 and lid 037. Print both parts in unfilled material. Use four M3 × 10 socket screws, two M3 nuts and electronics-safe neutral-cure silicone. Dry-fit both parts and route the coax before bonding anything.

| Part | Print file | Editable model |
| --- | --- | --- |
| Antenna cover | [011 STL](011-ATGM336H.stl) | [011 STEP](011-ATGM336H.step) |
| Receiver carrier | [150 STL](150-ATGM336H.stl) | [150 STEP](150-ATGM336H.step) |

## Antenna cover 011

The measured antenna is 20.2 × 6.1 × 6.18 mm. The 20.6 × 6.5 mm slot has 0.20 mm clearance per side and no support pads. Only the antenna window is 0.24 mm thick. The surrounding roof remains 0.60 mm thick.

1. Print as exported with the outside face flat on the bed. Handle the thin window gently.
2. Place the ceramic toward the window without pressing on it. Run the coax through the split end toward the screws. Check that the cover seats flush without screw force.
3. Lift out and secure with two small dabs of electronics-safe neutral-cure silicone between the antenna sides and the rails at the side openings. Leave the contact face, coax and connector clear. Allow to cure fully before turning over. Confirm retention, then refit using the original screws. Check reception outdoors.
4. Secure the cover with two M3 × 10 screws and two M3 nuts. For the left screen, rotate the cover a quarter turn to match the lid.

## Receiver carrier 150

The carrier assumes a 13 × 16 mm board, 1.6 mm thick. Check your board, rear components, connectors and cable reach before bonding.

Print one 150-ATGM336H.stl at 100% in the supplied orientation, back down. Check the short overhangs around the feet in your slicer. Use the same print for either screen position. Turn it 180° around the vertical axis for the left screen. Keep the original 150 for the NEO-6M.

### Dry fit first

1. Disconnect power. Place the 13 × 16 mm PCB against the rails with the five holes at the top and the shield facing the center of 028. Rest the lower edge on both stops. The 13.6 mm opening leaves 0.3 mm per side when centered.
2. Check that the rear components clear the 11.6 mm window and that the board rests flat on the two narrow rear ledges. Check the coax connector and the header solder joints for contact. Stop if anything forces the board forward.
3. Trial fit the feet on the two existing GPS pads. Route the coax through the open back toward the antenna notch. Try the wiring and lid 037 without pinching the cable or loading the socket.

### Assembly

1. Remove the PCB to solder the header if used. The long pins point inward. Follow the printed pin labels because the board is rotated relative to the listing photo.
2. Center the PCB on its stops. Apply a small dab of electronics-safe neutral-cure silicone in each gap between the side rails, joining the board edge to the carrier. Keep clear of contacts and connectors. Let it cure fully. The rails locate the board and the silicone retains it.
3. Connect the coax before installing the carrier if access is tight. Leave the five-way plug off while tightening the two remaining M3 × 10 screws into 028. The feet have 3.5 mm holes on 16.8 mm centers. No PCB screws or housing adhesive are needed.
4. Connect the harness, secure cable slack and check lid closure again before testing reception.
