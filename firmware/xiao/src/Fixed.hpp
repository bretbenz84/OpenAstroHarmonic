#pragma once
#include "Layout.hpp"
struct Patch { int x,y,w,h; };
constexpr int halo=11;
constexpr int tileW=100,tileH=48;
// N, W, E in screen coordinates. Rotate the dial independently of the text.
constexpr int badgeX[]={120+Layout::screenOffset(-101),120+Layout::screenOffset(51),120+Layout::screenOffset(51)};
constexpr int badgeY[]={120,120+Layout::screenOffset(88),120+Layout::screenOffset(-88)};
constexpr int dotX(int center,int pitchPixels) { return center+Layout::screenOffset(pitchPixels); }
constexpr int dotY(int center,int rollPixels) { return center+Layout::screenOffset(rollPixels); }
constexpr Patch digits={89,16,62,24}, instructions={71,173,98,42}, waiting={71,104,98,33};
constexpr int delta(int a,int b) { return a>b?a-b:b-a; }
constexpr bool jitter(int x,int y,int a,int b) {
    return a>=0 && delta(x,a)<=1 && delta(y,b)<=1;
}
constexpr Patch area(int x,int y) { return {x-halo,y-halo,2*halo+1,2*halo+1}; }
constexpr Patch travel(int x,int y,int a,int b) {
    return {(x<a?x:a)-halo,(y<b?y:b)-halo,delta(x,a)+2*halo+1,delta(y,b)+2*halo+1};
}
constexpr bool fitsTile(Patch p) { return p.w<=tileW && p.h<=tileH; }
