#include "../firmware/touch/src/PanelFont.hpp"
#include <cassert>
#include <initializer_list>

int main() {
    using PanelFont::width;
    assert(width("GPS  NO FIX",2)>0 && width("GPS  NO FIX",2)<115);
    assert(width("-- IN VIEW",2)>0 && width("-- USED",2)>0);
    assert(width("99 IN VIEW",2)+width("99 USED",2)<=165);
    assert(width("STOP",2)>0 && width("STOP",2)<=52);
    assert(width("HOME",2)>0 && width("HOME",2)<=56);
    assert(width("DEC^ ALTv RA> <AZ N W E",3)>0);
    assert(width("RA>",3)<=56 && width("DEC^",3)<=78);
    assert(width("00:00",5)>0 && width("00:00",5)==width("19:48",5));
    assert(width("23:59",5)<=152);
    assert(width("A",5)==0);
    assert(width("180.00000 W",PanelFont::Coordinate)<=160);
    assert(width("90.00000 N",PanelFont::Coordinate)>width("90.00000 N",2));
    assert(width("NO FIX",2)+20+width("254 SATS",2)<=160);
    assert(width("LAST FIX",2)<88);
    for(const char *s : {"2.49 in","COARSE"}) {
        assert(width(s,PanelFont::Coordinate)>0 && width(s,PanelFont::Coordinate)<=98);
    }
    static uint16_t pixels[240*240];
    assert(PanelFont::draw(pixels,120,120,"STOP",2,0xf800));
    bool edge=false, solid=false;
    for(auto pixel:pixels) {
        solid |= pixel==0xf800;
        edge |= pixel!=0 && pixel!=0xf800;
    }
    assert(edge && solid);
    assert(PanelFont::blend(0xf800,0,15)==0);
    assert(PanelFont::blend(0xf800,0,0)==0xf800);
}
