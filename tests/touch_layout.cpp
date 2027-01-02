#include <cassert>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include "../firmware/touch/src/Layout.hpp"

int main() {
    using namespace Layout;
    assert(Count==6 && TimePage==0 && GpsPage==1 && Level==2 && Equatorial==3 && Adjustment==4 && Settings==5);
    assert(settingsRows[2].contains(120,120));
    assert(!motorPage(Settings) && motorPage(Equatorial) && motorPage(Adjustment));
    assert(arrow(14,120)==-1 && arrow(226,120)==1);
    assert(!strcmp(satUnit(0),"SATS") && !strcmp(satUnit(1),"SAT") && !strcmp(satUnit(12),"SATS"));
    for(int h=0;h<24;++h) {
        assert(displayHour(h,false)==h);
        assert(displayHour(h,true)==(h%12?h%12:12));
    }
    for(bool eq:{false,true}) {
        int area[GoKey+1]={};
        for(int y=0;y<240;++y) for(int x=0;x<240;++x) {
            bool inside=(x-120)*(x-120)+(y-120)*(y-120)<=120*120;
            auto check=[&](std::initializer_list<Key> keys) {
                int matches=0;
                for(auto k:keys) if(k.contains(x,y)) {
                    ++matches;
                    assert(!arrow(x,y) && inside);
                }
                assert(matches<=1);
            };
            check({standaloneRows[0],standaloneRows[1],standaloneRows[2],standaloneRows[3]});
            check({settingsRows[0],settingsRows[1],settingsRows[2],settingsRows[3],settingsRows[4]});
            check({displayRows[0],displayRows[1],displayRows[2],displayRows[3],languagePrev,languageBack,languageNext});
            check({pairKey,backKey});
            check({localClock});
            check({syncKey});
            check({displayRows[0],displayRows[1],displayRows[2],displayRows[3],backKey});
            check({rateKey,trackingKey,radiusKey,unitsKey,backKey});
            check({radiusSteps[0],radiusSteps[1],radiusSteps[2],radiusSteps[3],unitKey,saveKey,cancelKey});
            check({levelAction});
            int outward=x<120?120-x:x-120;
            if(arrowPixel(outward,y-120)) {
                assert(inside && arrow(x,y)==(x<120?-1:1));
                assert(outward>=94 && outward<=117 && y>=74 && y<=166);
            }
            Region r=region(x,y,eq);
            if(r!=Outside) assert(inside && !arrow(x,y));
            if((x-120)*(x-120)+(y-120)*(y-120)<=900) assert(r==Center);
            if(y==80 && (x==25 || x==215)) assert(r==(x<120?West:East));
            ++area[r];
        }
        assert(region(120,120,eq)==Center && area[Center]>56*36);
        assert(region(120,71,eq)==North && region(120,171,eq)==South);
        assert(region(58,120,eq)==West && region(182,120,eq)==East);
        assert(area[North]>62*36 && area[South]>62*36);
        assert(area[West]==area[East] && area[West]>54*36);
        assert(area[SetKey]==area[GoKey]);
        if(eq) {
            assert(area[TrackingKey]>50*28 && area[TrackingKey]==area[ParkKey] && area[SetKey]>68*32);
            assert(region(87,32,true)==TrackingKey && region(151,26,true)==ParkKey);
            for(int y=0;y<=41;y++)
                for(int x=118;x<=122;x++) assert(region(x,y,true)==Outside);
            for(int y=42;y<46;++y) assert(region(120,y,true)==Outside);
            for(int y=46;y<=55;++y)
                for(int x=60;x<=180;++x) assert(region(x,y,true)==North);
        }
        else assert(!area[TrackingKey] && !area[ParkKey] && !area[SetKey]);
        printf("%s up %d down %d sides %d stop %d home %d\n",eq?"RA":"AZ",area[North],area[South],area[West],area[Center],area[SetKey]);
    }
}
