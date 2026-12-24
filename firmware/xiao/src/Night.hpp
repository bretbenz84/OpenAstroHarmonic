#pragma once
#include <stdint.h>
// Signed axes are in hundredths of a degree.
enum Grade { ADJUST_LEG, GOOD_LEVEL, PERFECT_LEVEL };
constexpr Grade gradeTilt(int p,int r) {
    return p*p+r*r<=100 ? PERFECT_LEVEL : (p*p+r*r<=2500 ? GOOD_LEVEL : ADJUST_LEG);
}
struct Night {
    enum Mode { ACTIVE, DIMMED, ASLEEP };
    Mode mode=ACTIVE;
    bool stable=false;
    uint32_t since=0;
    int baseP=0, baseR=0;
    unsigned moved=0;
    void update(uint32_t now,bool valid,int p,int r,bool motion) {
        if (mode==ASLEEP) {
            int32_t dp=p-baseP, dr=r-baseR;
            if(valid && dp*dp+dr*dr>=35*35) ++moved;
            else moved=0;
            if(!motion && moved<3) return;
            mode=ACTIVE;
            stable=false;
            moved=0;
            return;
        }
        if (!valid || motion || gradeTilt(p,r)==ADJUST_LEG) {
            stable=false;
            mode=ACTIVE;
            return;
        }
        if(!stable) { stable=true; since=now; }
        if(mode==ACTIVE && now-since>=10000U) {
            mode=DIMMED;
            since=now;
        } else if(mode==DIMMED && now-since>=300000U) {
            mode=ASLEEP;
            baseP=p; baseR=r;
        }
    }
};
