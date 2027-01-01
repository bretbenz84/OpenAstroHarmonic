#pragma once

// The left housing turns both the panel and the MPU 180 degrees from
// their right-hand mounts. Legacy xiao and remote builds use the left layout.
#if defined(OAH_SCREEN_LEFT) && defined(OAH_SCREEN_RIGHT)
#error "Choose only one Open AstroWedge PA screen side"
#endif
namespace Layout {
#ifdef OAH_SCREEN_RIGHT
constexpr bool left = false;
#else
constexpr bool left = true;
#endif
constexpr int rotation = left ? 3 : 1;
// Rotate leg badges and bubble coordinates around the center of the dial.
constexpr int screenOffset(int value) { return left ? value : -value; }
}
