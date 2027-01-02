// c++ -std=c++17 firmware/tests/phone.cpp -o /tmp/phone && /tmp/phone
#define OAE_PHONE 1
#include "../esp32/src/CivilTime.hpp"
#include <cassert>
#include <initializer_list>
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
            assert((op==ParkMount)==(mode==36 && !(flags&(Moving|Remote))));
            if(mode==32+Halt) assert(op==Halt);
            else if(flags&(Moving|Remote)) assert(op==Idle);
            else if(flags&Tracking) assert(op==Idle || op==TrackOff || op==ParkMount);
            else if(mode==35) assert(op==ReturnHome);
            else if(op==PhoneSync) assert(!(flags&Referenced));
        }
    }
    static_assert(32+ParkMount==36,"Park command");
    f.mode=36; status.flags=Referenced|Tracking;
    status.token=f.challenge+25;
    assert(Phone::action(f,status)==Idle);
    status.token=f.challenge; status.ack=f.id;
    assert(Phone::action(f,status)==Idle);
    Phone::ParkReport report;
    assert(report.update(status,1)==ParkUnknown);
    for(auto phase:{NotParked,ParkingNow,ParkComplete}) {
        for(int sats=-1;sats<255;sats++) {
            auto word=withPark(withView(86399,sats),phase);
            assert(viewCount(word)==(sats<0?255:sats));
            assert((word&0x1ffff)==86399 && parkState(word)==phase);
        }
    }
    status.flags=0; status.a=withPark(0,ParkComplete);
    assert(report.update(status,1)==ParkComplete);
    status.page=1; status.flags=Moving;
    assert(report.update(status,3)==ParkUnknown);
    status.page=0; status.a=withPark(0,ParkingNow);
    assert(report.update(status,1)==ParkingNow);
    status.page=1; status.token+=9;
    assert(report.update(status,3)==ParkUnknown);
    status.page=0; status.flags=0; status.a=withPark(0,ParkComplete);
    assert(report.update(status,1)==ParkComplete);
    status.page=1; ++status.ack;
    assert(report.update(status,3)==ParkUnknown);
    assert(parkState(withView(55,6))==ParkUnknown);
    PanelPrefs prefs;
    for(unsigned i=0;i<6;i++) {
        assert(Phone::change(prefs,64+i,0));
        assert(!Phone::change(prefs,64+i,4));
    }
    assert((prefs.pack()&1023)==0);
    assert(Phone::change(prefs,70,0x92da)); // 482.6 mm
    assert(prefs.pack()==0x564b6800U && prefs.metric && prefs.radius==4826);
    assert(Phone::change(prefs,67,1) && prefs.radiusWord()==0x92da);
    for(int n:{-1,0,32768,65536}) assert(!Phone::change(prefs,70,n));
    const auto metricPrefs=prefs.pack();
    assert(Phone::change(prefs,71,0) && !prefs.metric);
    assert((prefs.pack()^metricPrefs)==(1U<<25));
    assert(Phone::change(prefs,71,1) && prefs.pack()==metricPrefs);
    for(int n:{-1,2,256,65536}) assert(!Phone::change(prefs,71,n));
    assert(prefs.pack()==metricPrefs && !Phone::change(prefs,72,0));
    f.mode=71; f.id=1; status.ack=0; status.token=f.challenge;
    for(int flags=0;flags<256;flags++) {
        status.flags=flags;
        f.mode=Phone::languageMode;
        assert(Phone::action(f,status)==Idle);
        f.mode=71;
        assert(Phone::action(f,status)==Idle);
    }
    f.mode=70; f.id=1; status.ack=0; status.flags=0; status.token=f.challenge;
    assert(Phone::action(f,status)==Idle);
    f.mode=Halt+10;
    assert(!f.allowed(f.challenge,0));
}
