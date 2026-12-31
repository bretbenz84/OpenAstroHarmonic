#pragma once
// MPU-6050 rotated 180 degrees about Z. Both horizontal signs now match
// the tripod convention directly. The ESP32 already applied sensor offsets.
constexpr bool sensorTurned180=true;
constexpr int tripodAxis(int calibrated) { return sensorTurned180 ? calibrated : -calibrated; }
// Looking north, positive pitch means north high and positive roll means west low.
// For an equilateral footprint the heights, relative to center, are proportional
// to the dot products with (N,E) = (1,0), (-.5,-.866), (-.5,+.866).
struct LegCue {
    int leg; // 0 north, 1 rear west, 2 rear east
    int correction; // positive = raise, negative = lower. Scaled by 1000 for the 120-degree projections.
};
inline LegCue chooseLeg(int p,int r,int held) {
    const int h[3]={1000*p,-500*p-866*r,-500*p+866*r};
    int lo=0,hi=0;
    for(int i=1;i<3;i++) {
        if(h[i]<h[lo]) lo=i;
        if(h[i]>h[hi]) hi=i;
    }
    if(lo==hi) return {-1,0};
    // Keep the middle foot stationary. Bring one extreme to its height at a time.
    const int middle=h[3-hi-lo];
    const int up=middle-h[lo], down=h[hi]-middle;
    // Stick with the chosen leg until close to the target, even if the other
    // leg becomes the larger correction. Prefer raising for a fresh tie.
    if(held==lo && up>5000) return {lo,up};
    if(held==hi && down>5000) return {hi,-down};
    if(up>=down) return {lo,up};
    return {hi,-down};
}

// Input is hundredths of a degree. The 19-inch radius is horizontal.
// Convert plane slope into approximate vertical correction, in 0.01 inches.
// The small-angle approximation is for final leveling within 5 degrees.
inline int liftHundredths(int correction) {
    long long magnitude=correction<0 ? -1LL*correction : correction;
    // 19 * pi / 180 = 0.33161256. Projection in chooseLeg is scaled by 1000.
    return int((magnitude*331613LL+500000000LL)/1000000000LL);
}
