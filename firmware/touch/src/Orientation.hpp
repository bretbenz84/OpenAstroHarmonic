#pragma once

namespace Panel {
#ifdef OAE_TOUCH_LEFT
// Draft 28 left pocket turns the MPU 180 degrees about vertical.
// Convert the calibrated link values to the original tripod coordinates.
constexpr int sensorSign=-1;
constexpr int dialSign=-1; // View the tripod from the opposite side.
constexpr int rotation=3; // GC9A01 counterclockwise quarter turn
#else
constexpr int sensorSign=1;
constexpr int dialSign=1;
constexpr int rotation=0;
#endif

// Unrotated C3 leg anchors, independent of the XIAO build flags.
constexpr int legX[]={198,69,69},legY[]={120,32,208};
constexpr int badge(int position) { return 120+dialSign*(position-120); }
constexpr int bubbleOffset(int linkValue) { return -dialSign*sensorSign*linkValue; }
inline void orientTouch(int &x,int &y) {
    if(rotation==3) {
        int rawX=x;
        x=239-y;
        y=rawX;
    }
}
}
