#pragma once
#include "PanelGlyphs.hpp"

namespace PanelFont {
constexpr int Coordinate=4;
inline const Face &face(int size) {
    if(size==Coordinate) return coordinate;
    return size==5?clock:size==3?axis:body;
}
inline int width(const char *text,int size) {
    const Face &f=face(size);
    int total=0;
    for(const char *p=text;*p;++p) {
        if(*p<32 || *p>126 || !f.glyph[*p-32].width) return 0;
        total+=f.glyph[*p-32].width;
    }
    return total;
}

// Blend with the actual background, including illuminated and pressed keys.
inline uint16_t blend(uint16_t bg,uint16_t fg,int alpha) {
    if(alpha==15) return fg;
    int inv=15-alpha;
    int r=((bg>>11)*inv+(fg>>11)*alpha+7)/15;
    int g=(((bg>>5)&63)*inv+((fg>>5)&63)*alpha+7)/15;
    int b=((bg&31)*inv+(fg&31)*alpha+7)/15;
    return (r<<11)|(g<<5)|b;
}
inline bool draw(uint16_t *pixels,int x,int y,const char *text,int size,uint16_t color) {
    int span=width(text,size);
    if(!span) return false;
    const Face &f=face(size);
    x-=span/2;
    y-=f.height/2;
    for(const char *p=text;*p;++p) {
        const Glyph &glyph=f.glyph[*p-32];
        const uint8_t *bits=f.alpha+glyph.start;
        for(int row=0;row<f.height;++row) {
            if(y+row<0 || y+row>=240) continue;
            for(int col=0;col<glyph.width;++col) {
                if(x+col<0 || x+col>=240) continue;
                int i=row*glyph.width+col;
                int a=i&1?bits[i/2]&15:bits[i/2]>>4;
                if(a) {
                    uint16_t &dst=pixels[(y+row)*240+x+col];
                    dst=blend(dst,color,a);
                }
            }
        }
        x+=glyph.width;
    }
    return true;
}
}
