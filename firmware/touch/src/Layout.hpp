#pragma once
namespace Layout {
enum Page {TimePage,GpsPage,Level,Equatorial,Adjustment,Settings,Count};
constexpr bool motorPage(int p) { return p==Equatorial || p==Adjustment; }
struct Key {
    int x,y,w,h;
    bool contains(int a,int b) const {
        return a>=x-w/2 && a<x-w/2+w && b>=y-h/2 && b<y-h/2+h;
    }
};
constexpr Key localClock{120,86,180,52},
    syncKey{120,198,132,38},
    levelAction{120,202,132,34};
enum Menu { MainMenu, DisplayMenu, MountMenu, AboutMenu, BluetoothMenu, RadiusMenu, LanguageMenu };
constexpr Key displayRows[]={{120,55,160,34},{120,93,172,34},
                             {120,131,172,34},{120,169,166,34}};
constexpr Key standaloneRows[]={{120,59,148,34},{120,99,164,34},
                               {120,139,164,34},{120,179,148,34}};
constexpr Key settingsRows[]={{120,49,142,30},{120,83,162,30},{120,117,168,30},
                              {120,151,162,30},{120,185,142,30}};
constexpr Key languagePrev{66,201,32,30}, languageNext{174,201,32,30}, languageBack{120,201,68,30};
constexpr Key pairKey{120,150,160,40};
constexpr Key rateKey=displayRows[0],trackingKey=displayRows[1],
              radiusKey=displayRows[2],unitsKey=displayRows[3];
constexpr Key radiusSteps[]={{76,94,80,36},{164,94,80,36},{76,135,80,36},{164,135,80,36}};
constexpr Key unitKey{77,176,72,34},saveKey{163,176,72,34},cancelKey{120,212,84,28};
constexpr Key backKey{120,206,102,30};
// Taper B follows the glass from radius 97 at the center to 117 at
// the tips. The motor wedges follow the same curve with a 5 px gutter.
inline int taperRadius(int vertical) {
    return 97*46+20*(vertical<0?-vertical:vertical);
}
inline int arrow(int x,int y) {
    if(y<70 || y>170) return 0;
    int dx=x-120,dy=y-120;
    int limit=taperRadius(dy)-5*46;
    if((dx*dx+dy*dy)*46*46<limit*limit) return 0;
    return dx<0?-1:1;
}
inline bool arrowPixel(int outward,int vertical) {
    int rr=outward*outward+vertical*vertical;
    int inner=taperRadius(vertical);
    return rr<=117*117 && rr*46*46>=inner*inner;
}
inline bool octagon(int x,int y,int radius) {
    int ax=x<0?-x:x,ay=y<0?-y:y;
    return ax<=radius && ay<=radius && ax+ay<=(radius*141+50)/100;
}

constexpr int displayHour(int hour,bool twelveHour) {
    return twelveHour ? (hour+11)%12+1 : hour;
}
constexpr const char *satUnit(int count) { return count==1?"SAT":"SATS"; }

enum Region {Outside,Center,North,South,West,East,TrackingKey,ParkKey,SetKey,GoKey};
// The outer rim follows the glass. Reserve the two side strips for navigation.
// The four wedges share a neutral gap around STOP and along the diagonals.
inline Region region(int x,int y,bool eq) {
    int dx=x-120,dy=y-120;
    int r2=dx*dx+dy*dy;
    if(r2>116*116) return Outside;
    if(eq && y<=41) return dx< -2?TrackingKey:dx>2?ParkKey:Outside;
    if(eq && y>=190) return dx< -2?SetKey:dx>2?GoKey:Outside;
    if(eq && (y<46 || y>185)) return Outside;
    int ax=dx<0?-dx:dx,ay=dy<0?-dy:dy;
    int limit=taperRadius(ay)-5*46;
    if(r2*46*46>=limit*limit) return Outside;
    if(octagon(dx,dy,30)) return Center;
    if(octagon(dx,dy,34)) return Outside;
    int split=5*ay-4*ax;
    if(split>13) return dy<0?North:South;
    if(split< -13) return dx<0?West:East;
    return Outside;
}
}
