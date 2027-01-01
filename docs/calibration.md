# Motion setup and calibration

## Before applying power

1. Remove the telescope and support the head. Check that the [azimuth bearing catch](base.md#azimuth-bearing-stack) is secured against rotation.
2. Check the bearing caps, couplers and belt tension. Remove the tensioning cam. Move both axes by hand through the intended range. Watch for cable strain, rubbing and contact with the cover.
3. Set conservative motor current and travel limits. Keep altitude within the available mechanical clearance and inside ±5° of the [selected cradle center](../README.md#choose-one-latitude-cradle). The 9:1 reduction increases the force available in a jam.

## Altitude calibration

The rear-facing 19° cradle reverses the ALT screw direction for increasing altitude. Point the rear block toward the pole, verify the sign of a short manual correction and recalibrate.

For a 1.25 mm lead and a 60 mm drop, the screw moves approximately 1.047 mm per degree at center. Multiply by nine motor turns per screw turn to obtain about **7.54 motor output turns per degree**, or 45 seconds per degree at 10 rpm. Count turns at the motor pulley. Include the motor gearbox and microstepping only once in the controller setting.

1. Keep automatic corrections off. Start near the center of travel. Use short manual commands to check up, down, left and right. Stop if an axis binds or moves in the wrong direction.
2. Record the starting altitude. Command a small altitude change within the available travel and measure the actual change independently.
3. For a controller using steps per degree, multiply the current setting by **commanded angle ÷ measured angle**, using absolute changes in degrees. If the axis does not move, check the drive and wiring before adjusting the setting.
4. Repeat in both directions. Travel varies slightly away from center. Check clearance and cable slack again before enabling [automatic corrections](../software/README.md).
