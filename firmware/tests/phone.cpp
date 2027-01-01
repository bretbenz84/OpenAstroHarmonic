// c++ -std=c++17 firmware/tests/phone.cpp -o /tmp/phone && /tmp/phone
#define OAE_PHONE 1
#include "../esp32/src/CivilTime.hpp"
#include <cassert>
#include "../touch/src/PhoneControl.hpp"
using namespace TouchLink;

int main() {
    // Same Sacramento UTC fixture as the iOS protocol tests.
    uint8_t bytes[]={2,0,120,86,52,18,240,222,58,0,64,157,70,255,27,1,1,0,0,5};
    PhoneData f;
    static_assert(sizeof bytes==sizeof f,"packet mismatch");
    memcpy(&f,bytes,sizeof f);
    assert(f.latitude==3858160 && f.longitude==-12149440);
    assert(f.challenge==0x12345678);
    for(int flags=0;flags<256;++flags)
        assert(f.allowed(f.challenge+1,flags)==!(flags&240));
    assert(!f.allowed(f.challenge+25,0));
    assert(!f.allowed(f.challenge-1,0));
    auto rule=Civil::locate(f.latitude,f.longitude);
    int offset=Civil::mountHours(Civil::at(rule,2027,1,1,0,0));
    assert(offset==-8);
    int y=2027,m=1,d=1,minutes=0;
    Civil::shift(y,m,d,minutes,offset*60);
    assert(y==2026 && m==12 && d==31 && minutes==16*60);
    Request r={};
    r.tag=version;
    r.token=f.challenge;
    Gate g;
    r.crc=checksum(r);
    assert(!g.accept(r,r.token,0));
    r.action=PhoneSync;
    r.phone=f;
    r.crc=checksum(r);
    assert(g.accept(r,r.token,50));
    assert(!g.accept(r,r.token,100));
    r.phone.hour++;
    assert(!valid(r));
    Status status={};
    status.token=f.challenge;
    status.ack=9;
    f.mode=3;
    assert(Phone::action(f,status)==PhoneSync);
    for(int flags=0;flags<256;++flags) {
        status.flags=flags;
        for(int mode=0;mode<256;++mode) {
            f.mode=mode;
            auto op=Phone::action(f,status);
            assert(op!=ParkMount);
            if(mode==32+Halt) assert(op==Halt);
            else if(flags&(Moving|Remote)) assert(op==Idle);
            else if(flags&Tracking) assert(op==Idle || op==TrackOff);
            else if(op==ReturnHome) assert(flags&Referenced);
            else if(op==PhoneSync) assert(!(flags&Referenced));
        }
    }
    PanelPrefs prefs;
    for(unsigned i=0;i<6;i++) {
        assert(Phone::change(prefs,64+i,0));
        assert(!Phone::change(prefs,64+i,4));
    }
    assert(prefs.pack()==0x4f410400);
    f.mode=Halt+10;
    assert(!f.allowed(f.challenge,0));
}
