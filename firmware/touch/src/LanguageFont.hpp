#pragma once
#include "PanelFont.hpp"
#include "LanguageGlyphs.hpp"

namespace LanguageFont {
// All catalog characters are in the BMP. Include the regional font face for CJK.
inline uint32_t next(const char *&text,unsigned language) {
    uint32_t code=uint8_t(*text++);
    if(code<128) return code;
    if(code<0xc2 || code>=0xf0) return '?';
    int remaining=code<0xe0?1:2;
    code&=remaining==1?31:15;
    while(remaining--) {
        if((*text&0xc0)!=0x80) return '?';
        code=(code<<6)|(*text++&63);
    }
    unsigned face=language==11?2:language==12?3:language==13?1:0;
    return code>=0x3000?code+(face<<16):code;
}
inline const Glyph *find(uint32_t code,bool small) {
    const Glyph *table=small?smallTable:normalTable;
    int lo=0,hi=sizeof(normalTable)/sizeof(Glyph);
    while(lo<hi) {
        int mid=(lo+hi)/2;
        if(table[mid].code==code) return table+mid;
        if(table[mid].code<code) lo=mid+1;
        else hi=mid;
    }
    return nullptr;
}
inline int width(const char *text,unsigned language,bool small) {
    int span=0;
    while(*text) {
        const Glyph *g=find(next(text,language),small);
        if(!g) return 0;
        span+=g->width;
    }
    return span;
}
inline bool draw(uint16_t *pixels,int x,int y,const char *text,unsigned language,
                 bool small,int limit,uint16_t color) {
    int span=width(text,language,small);
    if(!small && span>limit) {
        small=true;
        span=width(text,language,small);
    }
    if(!span) return false;
    const int height=small?13:17;
    const int fit=span>limit?limit:span;
    x-=fit/2;
    y-=height/2;
    int offset=0;
    while(*text) {
        const Glyph &g=*find(next(text,language),small);
        const uint8_t *data=(small?smallPixels:normalPixels)+g.start;
        int left=offset*fit/span;
        offset+=g.width;
        int w=offset*fit/span-left;
        for(int row=0;row<height;row++) {
            if(unsigned(y+row)>=240) continue;
            for(int col=0;col<w;col++) {
                if(unsigned(x+left+col)>=240) continue;
                int i=row*g.width+col*g.width/w;
                int alpha=i&1?data[i/2]&15:data[i/2]>>4;
                if(alpha) {
                    uint16_t &dst=pixels[(y+row)*240+x+left+col];
                    dst=PanelFont::blend(dst,color,alpha);
                }
            }
        }
    }
    return true;
}
}
