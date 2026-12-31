#include <Arduino.h>
#include <wiring_private.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>
#include "LevelLink.hpp"
#include "DialUpdate.hpp"
#include "Tripod.hpp"
#include "DialScale.hpp"
#include "Steady.hpp"

// XIAO SAMD21, hardware SPI D8 clock / D10 MOSI
Adafruit_GC9A01A lcd(1,2,0); // CS, DC, RST
#include "Fixed.hpp"
GFXcanvas16 tile(tileW,tileH);
#include "Night.hpp"
Night night;
uint16_t ink, dim, grid, accent;
bool repaint=true;
constexpr int cx=120, cy=120;
volatile uint8_t inbox[LevelLink::length];
volatile bool pending=false;
#include "LevelPort.hpp"
// Draw a solid three-pixel annulus. Clip the scanlines to the active
// canvas so bubble updates restore the same pixels as the full dial.
void ring(Adafruit_GFX &g,int x,int y,int radius,uint16_t color) {
    int outer=radius+1, inner=radius-2;
    for(int dy=-outer;dy<=outer;dy++) {
        if(y+dy<0 || y+dy>=g.height()) continue;
        int hi=int(sqrtf((radius+1.5f)*(radius+1.5f)-dy*dy));
        if(abs(dy)>inner) {
            g.drawFastHLine(x-hi,y+dy,2*hi+1,color);
        } else {
            int lo=1+int(sqrtf((radius-1.5f)*(radius-1.5f)-dy*dy));
            g.drawFastHLine(x-hi,y+dy,hi-lo+1,color);
            g.drawFastHLine(x+lo,y+dy,hi-lo+1,color);
        }
    }
}
void dial(Adafruit_GFX &g,int x,int y) {
    g.fillRect(x-116,y-1,233,3,grid);
    g.fillRect(x-1,y-116,3,233,grid);
    for(int radius=36;radius<=108;radius+=24) ring(g,x,y,radius,radius==36?ink:dim);
    for(int i=-4;i<=4;i++) {
        int offset=i==0?0:(i>0?1:-1)*(12+24*abs(i));
        g.fillRect(x+offset-1,y-7,3,15,dim);
        g.fillRect(x-7,y+offset-1,15,3,dim);
    }
}
enum State {WAITING, LOST, INVALID, TILT, CENTERED, PERFECT};
struct FrameView {
    State state=WAITING;
    int x=-1,y=-1,tenths=-1,leg=-1,amount=-1,bar=0;
    bool raise=false;
};
void caption(const char* text,int x,int y,int size,uint16_t color) {
    tile.setTextColor(color);
    tile.setTextSize(size);
    tile.setCursor(x-(6*int(strlen(text))-1)*size/2,y);
    tile.print(text);
}
void marker(int i,int x,int y,bool on) {
    static const uint16_t glyphs[3][9]={
        {390,454,486,486,438,414,414,398,390},
        {387,387,387,403,443,443,238,238,198},
        {254,254,192,192,252,192,192,254,254}
    };
    tile.fillCircle(x,y,17,0);
    tile.fillCircle(x,y,15,on?accent:dim);
    if(!on) tile.fillCircle(x,y,13,0);
    for(int j=0;j<9;j++) for(int k=0;k<9;k++)
        if(glyphs[i][j] & (256>>k)) tile.fillRect(x-9+2*k,y-9+2*j,2,2,on?0:accent);
}
bool overlaps(Patch a,Patch b) {
    return a.x<b.x+b.w && b.x<a.x+a.w && a.y<b.y+b.h && b.y<a.y+a.h;
}
Patch badgeArea(int i) { return {badgeX[i]-17,badgeY[i]-17,35,35}; }
// Rebuild each changed area in RAM from the complete new scene. The halo is
// always last, including when a value changes underneath a stationary dot.
void render(Patch rect,const FrameView &f) {
    int x=cx-rect.x, y=cy-rect.y;
    tile.fillScreen(0);
    dial(tile,x,y);
    for(int i=0;i<3;i++) if(overlaps(rect,badgeArea(i)))
        marker(i,badgeX[i]-rect.x,badgeY[i]-rect.y,f.leg==i);
    if(f.tenths>=0 && overlaps(rect,digits)) {
        char text[16];
        snprintf(text,sizeof text,"%d.%d",f.tenths/10,f.tenths%10);
        int size=f.tenths<1000?2:1;
        int width=(6*int(strlen(text))-1)*size;
        tile.fillRect(digits.x-rect.x,digits.y-rect.y,digits.w,digits.h,0);
        caption(text,x-4,(size==2?21:24)-rect.y,size,accent);
        tile.drawCircle(x+width/2,24-rect.y,2,accent);
    }
    if(f.state==WAITING) {
        tile.fillRect(x-49,y-16,98,33,0);
        caption("WAITING",x,y-7,2,accent);
    } else if(overlaps(rect,instructions)) {
        const char *names[]={"WAITING","NO LINK","NO DATA","ADJUST","LEVEL","PERFECT"};
        char text[16];
        if(f.leg>=0) snprintf(text,sizeof text,"%s %c",f.raise?"RAISE":"LOWER","NWE"[f.leg]);
        else strcpy(text,names[f.state]);
        tile.fillRect(x-49,173-rect.y,98,18,0);
        tile.fillRect(x-30,191-rect.y,60,24,0);
        caption(text,x,175-rect.y,2,accent);
        if(f.leg>=0) {
            char inches[20];
            if(f.amount<0) strcpy(inches,"COARSE");
            else snprintf(inches,sizeof inches,"%d.%02d in",f.amount/100,f.amount%100);
            caption(inches,x,194-rect.y,1,ink);
            tile.fillRect(x-26,206-rect.y,52,4,grid);
            tile.fillRect(x-f.bar,206-rect.y,2*f.bar,4,ink);
        } else if(f.state>=CENTERED) tile.fillRect(x-20,196-rect.y,40,3,ink);
    }
    if(f.x>=0 && overlaps(rect,area(f.x,f.y))) {
        int u=f.x-rect.x,v=f.y-rect.y;
        tile.fillCircle(u,v,halo,0);
        const uint16_t dot=night.mode==Night::DIMMED ? 0x4208 : 0xFFFF;
        tile.fillCircle(u,v,8,dot);
        tile.fillCircle(u,v,4,0);
        tile.drawPixel(u,v,dot);
    }
    // Pack partial rows in place. One contiguous SPI transfer, no visible erase.
    uint16_t *pixels=tile.getBuffer();
    if(rect.w!=tileW)
        for(int row=1;row<rect.h;row++)
            memmove(pixels+row*rect.w,pixels+row*tileW,rect.w*sizeof(uint16_t));
    lcd.drawRGBBitmap(rect.x,rect.y,pixels,rect.w,rect.h);
}
void paint(State state,int p,int r) {
    static Steady number;
    static FrameView old;
    if(repaint || state<TILT) number.reset();
    FrameView f;
    f.state=state;
    if(state>=TILT) {
        float mag=sqrtf(float(p)*p+float(r)*r);
        f.tenths=number.add(mag);
        float scale=mag>0.f?dialRadius(mag)/mag:0.f;
        f.x=dotX(cx,lroundf(p*scale));
        f.y=dotY(cy,lroundf(r*scale));
        if(!repaint && state==old.state && jitter(f.x,f.y,old.x,old.y)) {
            f.x=old.x; f.y=old.y;
        }
        if(state==TILT) {
            LegCue cue=chooseLeg(p,r,old.leg);
            f.leg=cue.leg;
            f.raise=cue.correction>0;
            if(mag<=500.f) f.amount=liftHundredths(cue.correction);
            f.bar=int(26.f*sqrtf(fabsf(float(cue.correction))/450000.f));
            if(f.bar>26) f.bar=26;
        }
    }
    if(repaint) {
        for(int y=0;y<240;y+=tileH)
            for(int x=0;x<240;x+=tileW)
                render({x,y,x+tileW>240?240-x:tileW,tileH},f);
        repaint=false;
    } else {
        if(old.x!=f.x || old.y!=f.y) {
            Patch both=travel(f.x,f.y,old.x,old.y);
            if(old.x>=0 && f.x>=0 && fitsTile(both)) render(both,f);
            else {
                if(f.x>=0) render(area(f.x,f.y),f);
                if(old.x>=0) render(area(old.x,old.y),f);
            }
        }
        if(old.state==WAITING && state!=WAITING) render(waiting,f);
        if(old.tenths!=f.tenths) render(digits,f);
        if(old.leg!=f.leg) {
            if(old.leg>=0) render(badgeArea(old.leg),f);
            if(f.leg>=0) render(badgeArea(f.leg),f);
        }
        if(old.state!=state || old.leg!=f.leg || old.raise!=f.raise ||
           old.amount!=f.amount || old.bar!=f.bar) render(instructions,f);
    }
    old=f;
}

void backdrop(bool faint) {
    ink=faint?0x3000:0xC800;
    dim=faint?0x1800:0x6000;
    grid=faint?0x0800:0x3800;
    accent=faint?0x4000:0xF800;
    repaint=true;
    tile.setTextWrap(false);
}
void show(uint32_t now,State state,int p,int r,bool motion) {
    auto before=night.mode;
    night.update(now,state>=TILT,p,r,motion);
    if(before!=night.mode) {
        if(night.mode==Night::ASLEEP) {
            lcd.fillScreen(0);
            lcd.sendCommand(GC9A01A_DISPOFF);
            lcd.sendCommand(GC9A01A_SLPIN);
            delay(130);
            return;
        }
        if(before==Night::ASLEEP) {
            lcd.sendCommand(GC9A01A_SLPOUT);
            delay(130);
            lcd.sendCommand(GC9A01A_DISPON);
        }
        backdrop(night.mode==Night::DIMMED);
    }
    if(night.mode!=Night::ASLEEP) paint(state,p,r);
}
// Seeed Wire can wait for STOP inside its ISR. Only a completed loop
// proves that rendering and packet processing are still running.
// Keep the hardware timer independent of SysTick and incoming traffic.
static void armDisplayWatchdog() {
    // SAMD21 GCLK2, 32768 Hz / 32 = 1024 Hz nominal.
    GCLK->GENDIV.reg=GCLK_GENDIV_ID(2)|GCLK_GENDIV_DIV(4); // DIVSEL uses 2^(4+1)
    while(GCLK->STATUS.bit.SYNCBUSY) {}
    GCLK->GENCTRL.reg=GCLK_GENCTRL_ID(2)|GCLK_GENCTRL_SRC_OSCULP32K|GCLK_GENCTRL_DIVSEL|GCLK_GENCTRL_GENEN;
    while(GCLK->STATUS.bit.SYNCBUSY) {}
    GCLK->CLKCTRL.reg=GCLK_CLKCTRL_ID_WDT|GCLK_CLKCTRL_GEN_GCLK2|GCLK_CLKCTRL_CLKEN;
    while(GCLK->STATUS.bit.SYNCBUSY) {}
    WDT->CTRL.reg=0;
    while(WDT->STATUS.bit.SYNCBUSY) {}
    WDT->CONFIG.reg=WDT_CONFIG_PER(WDT_CONFIG_PER_2K_Val); // about two seconds
    WDT->CTRL.reg=WDT_CTRL_ENABLE;
    while(WDT->STATUS.bit.SYNCBUSY) {}
}
void setup() {
    LevelPort::begin();
    lcd.begin(12000000);
    lcd.setRotation(3); // Panel turned 180 degrees from the original rotation 1.
    backdrop(false);
    paint(WAITING,0,0);
    // Allow LCD power-up and initial rendering to finish before timing the loop.
    armDisplayWatchdog();
    Dial::startup();
}
void loop() {
    Dial::service();
    static uint32_t last=0;
    static bool seen=false;
    if(pending) {
        LevelLink::Frame f;
        noInterrupts();
        for(unsigned i=0;i<LevelLink::length;i++) f.bytes[i]=inbox[i];
        pending=false;
        interrupts();
        if(f.intact()) {
            last=millis(); seen=true;
            // Convert calibrated sensor readings to tripod axes before plotting or choosing a leg.
            int p=tripodAxis(f.pitch()), r=tripodAxis(f.roll());
            if(!(f.bytes[2]&1)) show(last,INVALID,0,0,f.bytes[2]&2);
            else {
                Grade grade=gradeTilt(p,r);
                State state=grade==PERFECT_LEVEL?PERFECT:(grade==GOOD_LEVEL?CENTERED:TILT);
                show(last,state,p,r,f.bytes[2]&2);
            }
        }
    }
    if(seen && millis()-last>=1000U) show(millis(),LOST,0,0,false);
    if(!WDT->STATUS.bit.SYNCBUSY) WDT->CLEAR.reg=WDT_CLEAR_CLEAR_KEY;
    delay(2);
}
