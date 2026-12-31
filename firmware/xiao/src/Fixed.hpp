#pragma once
struct Patch { int x,y,w,h; };
constexpr int halo=11;
constexpr int tileW=100,tileH=48;
// N, W, E in screen coordinates. Rotate the dial independently of the text.
constexpr int badgeX[]={19,171,171}, badgeY[]={120,208,32};
constexpr int dotX(int center,int pitchPixels) { return center+pitchPixels; }
constexpr int dotY(int center,int rollPixels) { return center+rollPixels; }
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
