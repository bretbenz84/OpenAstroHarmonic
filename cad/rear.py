"""Rear thrust block 071 with its bearing seats on the new screw line. Same four M4 holes."""

from geometry import ALT, CARRY, REAR_SEAT, box, cut, cx, end_blank
from layout import axle, yy

bridge = end_blank(False)
bridge = cut(
    bridge,
    box(ALT.front + ALT.height + 2.9, yy, 72, 8, 27, 45, 1.8),
    axle(4.4, -65, 29),
    axle(ALT.socket_radius, ALT.back - 12, 12),
    axle(10.4, ALT.back - 12, 12 - ALT.lip),
    axle(ALT.socket_radius, ALT.front, 10),
    axle(9.15, ALT.front + ALT.lip, 10),
)
for y, h in CARRY:
    bridge = cut(
        bridge,
        cx(2.25, -46, 29, y, h),
        cx(4, -65, REAR_SEAT + 65, y, h),
        cx(2.25, -65, 30, y, h),
    )
assert bridge.isValid() and len(bridge.Solids()) == 1
