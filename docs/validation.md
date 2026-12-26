# Calibration and limitations

The first 9:1 prototype skipped motor belt teeth on loaded reversal. The reinforced revision and its removable tension tool have CAD checks only. Start with the head supported and the telescope removed. Verify direction, switch behavior and physical travel before powered operation. Set conservative current and travel limits inside ±5°. The reduction increases the force available in a jam.

## Altitude calibration

For a 1.25 mm lead and a 60 mm drop, the screw moves approximately 1.047 mm per degree at center. Multiply by nine motor turns per screw turn to obtain about **7.54 motor output turns per degree**, or 45 seconds per degree at 10 rpm. Count turns at the motor pulley. Include the motor gearbox and microstepping only once in the controller setting.

If your baseline is a direct-coupled screw with a 48 mm drop, the starting steps-per-degree multiplier is **11.25** (9 × 60 / 48). The two open belts preserve direction. Verify actual pitch and calibrate against measured angle. Travel is slightly nonlinear away from center. The CAD datum is 38.58° with a modeled ±5° adjustment.

## Modeled clearances

- No collisions at each 1° step through ±5° ALT
- Reported minimum gaps include cradle to yoke 0.6 mm, motor belt to block 0.6 mm, middle 48T to screw 48T 0.8 mm, 48T to yoke 0.8 mm, middle 48T to cover 0.85 mm, cradle to coupler 1.0 mm, cradle to cover 6.3 mm, drive block to azimuth hub 1.5 mm
- The block goes in, the cover slides on, and the screws can be reached with the [assembly sequence](altitude.md)
- Physical checks still needed include heat, vibration, screws, belt stretch, both axes moving at once, and real sizes of the coupler, motor and 16T

With the cover removed, a Ø3.4 mm driver envelope clears the lower passage at the center and both travel limits. The left M3 × 12 screw tip clears the screw pulley by 3.275 mm in CAD. Check actual screw length and free rotation before applying power.

The new bearing caps are retention stops with clearance. They do not preload the intermediate shaft. The nominal 1 mm shim gives 0.6 mm vertical clearance at the crown, and the 1.4 mm shim gives 0.2 mm. Check the printed cover clearance and clamp security. The CAD checks cannot predict belt tension or load-induced flex.

## Preliminary engineering estimates

These inherited calculations assume a 12.6 kg assembly and estimated head mass. The estimated motor torque at 9:1 is 21 N·mm with a dry screw and 14 N·mm with lubrication. Actual torque depends on speed, motor, current, friction and alignment. The CAD scripts do not reproduce the structural calculations below. No load rating or safety factor has been established by testing.

| Part and load | Factor | Bends |
|---|---|---|
| Yoke, 175 N forward and 125 N down at the pivot for weeks | 2.25 | 0.36 mm |
| Yoke, brief 100 N sideways added (rough estimate) | 3.3 | 0.35 mm |
| Drive block, belt pull for weeks (30 N screw belt, 15 N motor belt) | 3.32 | 0.165 mm against a 0.2 limit |
| Cradle arm, 175 N for weeks | 2.8 | 0.39 mm |
| Rear block, 175 N for weeks | 3.35 | 0.13 mm |
| Rear block, brief 450 N | 3.3 | 0.17 mm |

With 30 N on the motor belt the block fell below the estimated stiffness target, so keep that belt light. Each part was checked alone on rigid supports.

The estimates above used plain ABS and a target factor of two. Different materials, layer bonding, temperature, fastener preload and sustained creep change the result. Before loading, resolve bearing retention, measure end play and check both axes together, including cables and hard stops.
