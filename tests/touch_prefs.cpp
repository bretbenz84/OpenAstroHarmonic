#include "../firmware/touch/src/PanelPrefs.hpp"
#include <cassert>
#include <cstdio>
#include <cstdint>

int main() {
    PanelPrefs p;
    assert(p.rate==2 && p.brightness==1 && !p.twelveHour);
    assert(p.power(59999,false)==PanelPrefs::Awake);
    assert(p.power(60000,false)==PanelPrefs::Dimmed);
    assert(p.power(29999,true)==PanelPrefs::Awake);
    assert(p.power(30000,true)==PanelPrefs::Asleep);
    p.trackingSleep=false;
    assert(p.power(30000,true)==PanelPrefs::Awake);
    p.dim=3;
    assert(p.power(UINT32_MAX,true)==PanelPrefs::Awake);
    p.sleep=1;
    assert(p.power(899999,true)==PanelPrefs::Awake);
    assert(p.power(900000,true)==PanelPrefs::Asleep);
    p.dim=0; p.sleep=0;
    assert(p.power(30000,false)==PanelPrefs::Dimmed);
    assert(p.power(300000,false)==PanelPrefs::Asleep);
    p.dim=2; p.sleep=1;
    assert(p.power(299999,false)==PanelPrefs::Awake);
    assert(p.power(300000,false)==PanelPrefs::Dimmed);
    assert(p.power(uint32_t(29990u-uint32_t(-10)),false)==PanelPrefs::Awake);
    PanelPrefs loaded;
    assert(!loaded.load(0) && !loaded.load(UINT32_MAX));
    int valid=0;
    for(uint32_t mask=0;mask<1024;++mask) {
        uint32_t word=0x4f410400u|mask;
        if(loaded.load(word)) {
            ++valid;
            assert((loaded.pack()&1023)==mask);
            assert(loaded.radius==4826 && !loaded.metric);
            PanelPrefs restored;
            assert(restored.load(loaded.pack()) && restored.pack()==loaded.pack());
            assert(loaded.brightness<3 && loaded.rate<3 && loaded.sleep<3 && loaded.dim<4);
        }
    }
    assert(valid==3*3*3*4*2*2);
    PanelPrefs tripod;
    assert(tripod.length()==19 && tripod.lift(-150000)>0.497f && tripod.lift(150000)<0.498f);
    tripod.stepRadius(10);
    assert(tripod.length()==20);
    tripod.stepRadius(-10);
    for(int i=0;i<10;i++) tripod.stepRadius(1);
    assert(tripod.length()==20);
    tripod.stepRadius(-10);
    tripod.metric=true;
    assert(tripod.lift(150000)>12.63f && tripod.lift(-150000)<12.64f);
    tripod.stepRadius(1);
    assert(tripod.radius==4836);
    tripod.stepRadius(-1);
    assert(loaded.load(tripod.pack()) && loaded.radius==4826 && loaded.metric);
    for(int word=0;word<=65535;word++) {
        bool ok=tripod.setRadius(word);
        assert(ok==((word&32767)!=0));
        if(ok) assert(loaded.load(tripod.pack()) && loaded.radiusWord()==word);
    }
    puts("Panel preference and timer tests passed");
}
