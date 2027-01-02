#include <Arduino.h>
#include <SPI.h>
#ifdef OAE_TOUCH_DEMO
#include "DemoMount.hpp"
#else
#include <Wire.h>
#include <soc/i2c_struct.h>
#include "PanelReply.hpp"
#ifdef OAE_C3_OTA
#include "ScreenOta.hpp"
#endif
#endif
#include <Adafruit_GC9A01A.h>
#include "TouchLink.hpp"
#include "PanelPrefs.hpp"
#include "PanelFont.hpp"
#include "PanelText.hpp"
#include "LanguageFont.hpp"
#include <Preferences.h>
#include "TouchPad.hpp"
#include "Orientation.hpp"
#include "Layout.hpp"
#include "ZoneLabels.hpp"
#include "Tripod.hpp"
#include "DialScale.hpp"
#include "Fixed.hpp"
#include "Steady.hpp"

#ifdef OAE_PHONE
#include "Phone.hpp"
static TouchLink::PhoneData phoneRequest={};
#endif
using namespace TouchLink;
namespace {
Adafruit_GC9A01A lcd(10,2,-1);
GFXcanvas16 screen(240,240);
Status state={};
Request reply={};
#ifdef OAE_TOUCH_DEMO
Demo::Mount demo;
#else
portMUX_TYPE mux=portMUX_INITIALIZER_UNLOCKED;
Status inbox={};
uint32_t received=0, published=0;
bool hasData=false;
#endif
int32_t values[4][2]={};
uint8_t seenPages=0;
uint32_t viewAt=0;
Site panelSite;
bool online=false, dirty=true, blocked=true, down=false, sent=false, dragged=false;
uint8_t page=0, sequence=0, command=Idle;
PanelPrefs prefs;
uint8_t language=0,languagePage=0;
const char *tr(const char *key) { return PanelText::lookup(key,language); }
Preferences storage;
bool storageReady=false;
PanelPrefs::Power powerState=PanelPrefs::Awake;
bool zeroConfirmed=false;
bool showPress=false;
int arrowFlash=0;
constexpr uint16_t pressedColor=0xfba8; // warm highlight, distinct from solid red STOP
const char *accepted(uint8_t op) {
    switch(op) {
        case SyncGPS: return "GPS SYNCED";
#ifdef OAE_PHONE
        case PhoneSync: return "PHONE SYNCED";
#endif
        case Calibrate: return "LEVEL ZEROED";
        case Mark: return "HOME SET";
        case ReturnHome: return "GOING HOME";
        case ParkMount: return "PARKING";
        case TrackOn: return "TRACKING ON";
        case TrackOff: return "TRACKING OFF";
        case Halt: return "STOP SENT";
        default: return "OK";
    }
}
uint32_t started=0, lastInput=0, lastFrame=0, requested=0, noticeAt=0;
int originX=0,originY=0,heldLeg=-1;
const char *notice=nullptr;
constexpr uint16_t red=0xf800, soft=0xa000, edge=0x6000, fill=0x2800;
constexpr uint8_t levels[]={12,60,170};
const char *titles[]={"TIME","GPS","LEVEL","RA / DEC","ALT / AZ","SETTINGS"};

#ifndef OAE_TOUCH_DEMO
// Wire callbacks run on a different task. Never draw or operate motors here.
// Echo only a challenge processed by the UI loop, never one from the ISR.
void receive(int count) {
    Status s={};
    size_t n=0;
    while(Wire.available()) {
        int v=Wire.read();
        if(n<sizeof(s)) reinterpret_cast<uint8_t*>(&s)[n++]=v;
    }
#ifdef OAE_C3_OTA
    if(count==sizeof(C3Link::Packet) && n==sizeof(C3Link::Packet)) {
        C3Link::Packet packet;
        memcpy(&packet,&s,sizeof(packet));
        ScreenOta::receive(packet);
        return;
    }
#endif
    if(count!=sizeof(s) || n!=sizeof(s) || !valid(s) || s.page>=4) return;
#ifdef OAE_C3_OTA
    ScreenOta::pollSeen();
#endif
    // The C3 has one I2C peripheral. Discard leftovers if the previous
    // read was skipped. Wire runs both callbacks on the same slave task.
    I2C0.fifo_conf.tx_fifo_rst=1;
    I2C0.fifo_conf.tx_fifo_rst=0;
    portENTER_CRITICAL(&mux);
    const uint32_t now=millis();
    const bool continuous=hasData && now-received<200 && inbox.token+1U==s.token;
    const Request sample=reply;
    const uint32_t age=now-published;
    inbox=s; received=now; hasData=true;
    portEXIT_CRITICAL(&mux);
    // Fill the FIFO before the master clocks a read, independently of the
    // render loop. Never append another frame in the read callback.
    Request r=PanelReply::prepare(sample,s.token,age,continuous);
    Wire.slaveWrite(reinterpret_cast<const uint8_t*>(&r),sizeof(r));
}
#endif
void publish(uint32_t now) {
    Request r={state.token,version,sequence,command,uint8_t(jog(command)?prefs.rate:0),0,0};
#ifdef OAE_PHONE
    if(command!=Idle && sequence==phoneRequest.id &&
       (command==PhoneSync || phoneRequest.mode==32+command)) r.phone=phoneRequest;
#endif
    r.crc=checksum(r);
#ifdef OAE_TOUCH_DEMO
    reply=r;
#else
    portENTER_CRITICAL(&mux);
    reply=r; published=now;
    portEXIT_CRITICAL(&mux);
#endif
}
void message(const char *text,uint32_t now) {
    zeroConfirmed=false; notice=text; noticeAt=now; dirty=true;
}
void resetLevel();
void updateLink(uint32_t now) {
#ifdef OAE_TOUCH_DEMO
    Status s=demo.poll(now,reply);
    bool live=valid(s);
#else
    portENTER_CRITICAL(&mux);
    Status s=inbox;
    bool live=hasData && millis()-received<200;
    portEXIT_CRITICAL(&mux);
#endif
    if(live!=online) {
        showPress=false; online=live; blocked=true; down=false; command=Idle; dirty=true;
        seenPages=0; panelSite=Site{}; notice=nullptr;
    }
    if(live) {
        if((s.flags&Tracking) && !(state.flags&Tracking)) lastInput=now;
        state=s;
        if(s.page==1) { panelSite.update(s); seenPages|=2; }
        else {
            if(s.page==0) viewAt=now;
            values[s.page][0]=s.a;
            values[s.page][1]=s.b;
            seenPages|=1<<s.page;
        }
        if(command!=Idle && s.ack==sequence && (!jog(command) || s.result!=Done)) {
            static const char *const results[]={"OK","BUSY","SET HOME FIRST","NO GPS FIX","CHECK LEVEL","REJECTED","STOP TRACKING"};
            if(s.result==Done) {
                message(accepted(command),now);
                zeroConfirmed=command==Calibrate;
                if(zeroConfirmed) resetLevel();
            } else message(s.result<=StopTracking?results[s.result]:"ERROR",now);
            command=Idle; blocked=true;
        }
    }
    if(command!=Idle && !jog(command) && now-requested>550) {
        command=Idle; message("NO ACK",now);
    }
    if(notice && now-noticeAt>=(zeroConfirmed?1000U:1350U)) {notice=nullptr; dirty=true;}
}
void backlight(int duty) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcWrite(3,duty);
#else
    ledcWrite(0,duty);
#endif
}
void label(int x,int y,const char *text,int size=2,uint16_t color=red,int limit=172) {
    if(language && size!=3 && size!=5) {
        const char *translated=tr(text);
        if(translated!=text || uint8_t(*text)>=128 || strpbrk(text," ")!=nullptr) {
            if(LanguageFont::draw(screen.getBuffer(),x,y,translated,language,size==1,limit,color)) return;
        }
    }
    if(size>1 && PanelFont::draw(screen.getBuffer(),x,y,text,size,color)) return;
    screen.setTextSize(size); screen.setTextColor(color);
    screen.setCursor(x-int(strlen(text))*3*size+size/2,y-4*size+1);
    screen.print(text);
}
void clockText(char *buf,int seconds) {
    seconds=(seconds+86400)%86400;
    snprintf(buf,24,"%02d:%02d:%02d",seconds/3600,seconds/60%60,seconds%60);
}
// Same dial geometry as the XIAO, drawn into the full C3 canvas.
constexpr uint16_t ink=0xc800,dim=0x6000,grid=0x3800,accent=red;
Steady tiltReading;
int bubbleX=-1,bubbleY=-1;
void resetLevel() {
    tiltReading.reset();
    bubbleX=bubbleY=heldLeg=-1;
}
bool levelBusy() {
    return online && (state.flags&(Moving|Tracking));
}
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
void marker(int i,int x,int y,bool on) {
    static const char *const legs[]={"N","W","E"};
    screen.fillCircle(x,y,17,0);
    screen.fillCircle(x,y,15,on?accent:dim);
    if(!on) screen.fillCircle(x,y,13,0);
    label(x,y,legs[i],3,on?0:accent);
}

void drawLevel() {
    dial(screen,120,120);
    bool good=state.flags&LevelOK;
    int p=state.pitch,r=state.roll;
    float mag=hypotf(p,r);
    LegCue cue=chooseLeg(Panel::sensorSign*p,Panel::sensorSign*r,heldLeg);
    heldLeg=good && mag>50?cue.leg:-1;
    for(int i=0;i<3;++i) {
        int x=Panel::badge(Panel::legX[i]),y=Panel::badge(Panel::legY[i]);
        // Move only the lower leg clear of ZERO LEVEL on either screen side.
        if(y>180) { x=Panel::badge(36); y=179; }
        marker(i,x,y,heldLeg==i);
    }
    if(!good) {
        resetLevel();
        screen.fillRect(65,104,110,33,0);
        label(120,120,"NO DATA");
        return;
    }
    float scale=mag>0?dialRadius(mag)/mag:0;
    int x=120+lroundf(Panel::bubbleOffset(p)*scale),y=120+lroundf(Panel::bubbleOffset(r)*scale);
    if(!jitter(x,y,bubbleX,bubbleY)) { bubbleX=x; bubbleY=y; }
    // Move text out of the bubble's path near the vertical axis.
    int top=abs(bubbleX-120)<42 && bubbleY<51 ? 62 : 28;
    int tenths=tiltReading.add(mag);
    char text[48];
    snprintf(text,sizeof(text),"%d.%d",tenths/10,tenths%10);
    int size=tenths<1000?2:1;
    screen.fillRect(89,top-12,62,24,0);
    label(116,top,text,size);
    int span=size==1?6*strlen(text):PanelFont::width(text,size);
    screen.drawCircle(120+span/2,top-4,2,red);

    // Keep the bubble halo outside both lines and the correction bar.
    int line=abs(bubbleX-120)<60 && bubbleY>=124 ? 65 : 145;
    screen.fillRect(71,line-9,98,18,0);
    if(heldLeg>=0) screen.fillRect(71,line+9,98,29,0);
    else screen.fillRect(90,line+9,60,24,0);
    if(heldLeg>=0) {
        snprintf(text,sizeof(text),"%s %c",tr(cue.correction>0?"RAISE":"LOWER"),"NWE"[heldLeg]);
        label(120,line,text,2,red,96);
        if(mag>500) strcpy(text,"COARSE");
        else snprintf(text,sizeof(text),prefs.metric?"%.1f mm":"%.2f in",prefs.lift(cue.correction));
        label(120,line+21,text,PanelFont::Coordinate,red,96);
        int bar=min(26,int(26.f*sqrtf(fabsf(float(cue.correction))/450000.f)));
        screen.fillRect(94,line+33,52,4,grid);
        screen.fillRect(120-bar,line+33,2*bar,4,ink);
    } else {
        label(120,line,mag<=10?"PERFECT":"LEVEL",2,red,96);
        screen.fillRect(100,line+14,40,3,ink);
    }
}
void drawBubble() {
    if(bubbleX<0) return;
    screen.fillCircle(bubbleX,bubbleY,halo,0);
    screen.fillCircle(bubbleX,bubbleY,8,0xffff);
    screen.fillCircle(bubbleX,bubbleY,4,0);
    screen.drawPixel(bubbleX,bubbleY,0xffff);
}
uint8_t control();
using namespace Layout;
bool hit(Key key) { return key.contains(originX,originY); }
void keyLabel(Key k,const char *text,bool active=false,int size=1) {
    bool pressed=showPress && hit(k);
    screen.fillRoundRect(k.x-k.w/2,k.y-k.h/2,k.w,k.h,8,pressed?pressedColor:active?red:fill);
    screen.drawRoundRect(k.x-k.w/2,k.y-k.h/2,k.w,k.h,8,active?red:soft);
    label(k.x,k.y,text,size,(pressed||active)?0:red,k.w-8);
}
Menu menu=MainMenu;
PanelPrefs radiusDraft;
void savePrefs(uint32_t now) {
    if(!storageReady || storage.putUInt("options",prefs.pack())!=sizeof(uint32_t))
        message("NOT SAVED",now);
    dirty=true;
}
bool saveLanguage(int32_t id) {
    if(!PanelText::validLanguage(id)) return false;
    if(id==language) return true;
    if(!storageReady || storage.putUChar("language",uint8_t(id))!=1) return false;
    language=uint8_t(id);
#ifdef OAE_PHONE
    Phone::setLanguage(language);
#endif
    dirty=true;
    return true;
}
void settingsTap(uint32_t now) {
    if(menu==MainMenu) {
#ifdef OAE_PHONE
        const Menu items[]={DisplayMenu,MountMenu,BluetoothMenu,LanguageMenu,AboutMenu};
        for(int i=0;i<5;++i) if(hit(settingsRows[i])) menu=items[i];
#else
        const Menu items[]={DisplayMenu,MountMenu,LanguageMenu,AboutMenu};
        for(int i=0;i<4;++i) if(hit(standaloneRows[i])) menu=items[i];
#endif
        if(menu==LanguageMenu) languagePage=language/4;
#ifdef OAE_PHONE
    } else if(menu==BluetoothMenu && hit(pairKey)) {
        if(online && !Phone::connected()) Phone::setPairing(!Phone::panelPairingOpen());
#endif
    } else if(menu==LanguageMenu) {
        constexpr unsigned pages=(PanelText::count+3)/4;
        if(hit(languagePrev)) languagePage=(languagePage+pages-1)%pages;
        else if(hit(languageNext)) languagePage=(languagePage+1)%pages;
        else if(hit(languageBack)) menu=MainMenu;
        else for(int i=0;i<4;++i) {
            int id=4*languagePage+i;
            if(hit(displayRows[i]) && PanelText::validLanguage(id)) {
                if(saveLanguage(id)) menu=MainMenu;
                else message("NOT SAVED",now);
            }
        }
    } else if(menu==RadiusMenu) {
        const int steps[]={-10,10,-1,1};
        for(int i=0;i<4;++i) if(hit(radiusSteps[i])) {
            radiusDraft.stepRadius(steps[i]);
            return;
        }
        if(hit(unitKey)) radiusDraft.metric=!radiusDraft.metric;
        else if(hit(cancelKey)) menu=MountMenu;
        else if(hit(saveKey)) {
            prefs.setRadius(radiusDraft.radiusWord());
            savePrefs(now);
            menu=MountMenu;
        }
    } else if(hit(backKey)) menu=MainMenu;
    else {
        if(menu==DisplayMenu) {
            if(hit(displayRows[0])) {
                prefs.brightness=(prefs.brightness+1)%3;
                backlight(levels[prefs.brightness]);
            } else if(hit(displayRows[1])) prefs.dim=(prefs.dim+1)%4;
            else if(hit(displayRows[2])) prefs.sleep=(prefs.sleep+1)%3;
            else if(hit(displayRows[3])) prefs.twelveHour=!prefs.twelveHour;
            else return;
        } else if(menu==MountMenu) {
            if(hit(radiusKey)) {
                radiusDraft=prefs;
                menu=RadiusMenu;
                showPress=false;
                dirty=true;
                return;
            }
            if(hit(rateKey)) prefs.rate=(prefs.rate+1)%3;
            else if(hit(trackingKey)) prefs.trackingSleep=!prefs.trackingSleep;
            else if(hit(unitsKey)) prefs.metric=!prefs.metric;
            else return;
        } else return;
        savePrefs(now);
        return;
    }
    showPress=false;
    dirty=true;
}
void option(Key k,const char *title,const char *value) {
    bool pressed=showPress && hit(k);
    screen.fillRoundRect(k.x-k.w/2,k.y-k.h/2,k.w,k.h,8,pressed?pressedColor:fill);
    screen.drawRoundRect(k.x-k.w/2,k.y-k.h/2,k.w,k.h,8,soft);
    int gap=k.h>40?12:9;
    label(k.x,k.y-gap,title,1,pressed?0:red,k.w-6);
    label(k.x,k.y+5,value,2,pressed?0:red,k.w-6);
}
void drawSettings() {
    screen.drawCircle(120,120,118,edge);
    if(menu==MainMenu) {
        label(120,21,"SETTINGS",2,red,116);
#ifdef OAE_PHONE
        const char *names[]={"DISPLAY","MOUNT","BLUETOOTH","LANGUAGE","ABOUT"};
        const Key *rows=settingsRows;
        constexpr int globeRow=3;
#else
        const char *names[]={"DISPLAY","MOUNT","LANGUAGE","ABOUT"};
        const Key *rows=standaloneRows;
        constexpr int globeRow=2;
#endif
        for(unsigned i=0;i<sizeof(names)/sizeof(names[0]);++i) keyLabel(rows[i],names[i],false,2);
        const Key &k=rows[globeRow];
        int x=k.x-k.w/2+15;
        uint16_t color=showPress && hit(k)?0:red;
        screen.drawCircle(x,k.y,8,color);
        screen.drawFastHLine(x-8,k.y,17,color);
        for(int y=-7;y<=7;++y) {
            int dx=3-y*y/18;
            screen.drawPixel(x-dx,k.y+y,color);
            screen.drawPixel(x+dx,k.y+y,color);
        }
        return;
    }
    if(menu==LanguageMenu) {
        label(120,22,"LANGUAGE",2,red,116);
        for(int i=0;i<4;++i) {
            unsigned id=languagePage*4+i;
            if(id>=PanelText::count) break;
            Key k=displayRows[i];
            keyLabel(k,"",id==language);
            LanguageFont::draw(screen.getBuffer(),k.x,k.y,PanelText::names[id],id,false,k.w-8,
                               id==language || (showPress && hit(k))?0:red);
        }
        keyLabel(languagePrev,"<",false,2);
        keyLabel(languageNext,">",false,2);
        keyLabel(languageBack,"BACK");
        return;
    }
    if(menu==DisplayMenu) {
        static const char *const lightNames[]={"LOW","MEDIUM","HIGH"};
        static const char *const dimNames[]={"30 s","60 s","5 min","OFF"};
        static const char *const sleepNames[]={"5 min","15 min","NEVER"};
        label(120,22,"DISPLAY",2,red,116);
        option(displayRows[0],"BRIGHTNESS",lightNames[prefs.brightness]);
        option(displayRows[1],"AUTO DIM",dimNames[prefs.dim]);
        option(displayRows[2],"SCREEN SLEEP",sleepNames[prefs.sleep]);
        option(displayRows[3],"CLOCK FORMAT",prefs.twelveHour?"12 h":"24 h");
#ifdef OAE_PHONE
    } else if(menu==BluetoothMenu) {
        label(120,32,"BLUETOOTH");
        bool paired=Phone::connected(), pairing=Phone::panelPairingOpen();
        label(120,61,"OpenAstroWedgePA",1);
        if(pairing) {
            unsigned left=Phone::remaining();
            char timer[16];
            snprintf(timer,sizeof timer,language?"%u:%02u":"%u:%02u LEFT",left/60,left%60);
            label(120,182,timer,1);
        }
        label(120,88,!online?"OFFLINE":paired?"CONNECTED":pairing?"PAIRING":"READY");
        char info[64];
        if(pairing) snprintf(info,sizeof info,"PIN %06lu",(unsigned long)Phone::pin);
        else snprintf(info,sizeof info,"%s  %d",tr("SAVED PHONES"),Phone::bonds);
        label(120,113,info,pairing?2:1);
        if(online && !paired) keyLabel(pairKey,pairing?"CANCEL":"PAIR PHONE",false,2);
        else label(120,150,paired?"SECURE LINK":"CHECK MOUNT",1);
#endif
    } else if(menu==RadiusMenu) {
        char distance[20];
        snprintf(distance,sizeof distance,radiusDraft.metric?"%.1f mm":"%.2f in",radiusDraft.length());
        label(120,28,"TRIPOD RADIUS",2,red,132);
        label(120,55,distance,2);
        const char *inches[]={"-1","+1","-0.1","+0.1"};
        const char *mm[]={"-10","+10","-1","+1"};
        for(int i=0;i<4;++i) keyLabel(radiusSteps[i],radiusDraft.metric?mm[i]:inches[i],false,2);
        keyLabel(unitKey,radiusDraft.metric?"TO IN":"TO MM");
        keyLabel(saveKey,"SAVE",true);
        keyLabel(cancelKey,"CANCEL");
        return;
    } else if(menu==MountMenu) {
        static const char *const speedNames[]={"SLOW","MEDIUM","FAST"};
        label(120,22,"MOUNT",2,red,116);
        char distance[20];
        snprintf(distance,sizeof distance,prefs.metric?"%.1f mm":"%.2f in",prefs.length());
        option(radiusKey,"TRIPOD RADIUS",distance);
        option(unitsKey,"UNITS",prefs.metric?"METRIC":"IMPERIAL");
        option(rateKey,"SLEW SPEED",speedNames[prefs.rate]);
        option(trackingKey,"SLEEP WHILE TRACKING",prefs.trackingSleep?"30 s":"OFF");
    } else {
        label(120,28,"ABOUT");
#ifdef OAE_PHONE
        label(120,55,"LCD 1.4.0");
#else
        label(120,55,"LCD 1.2.0");
#endif
        char info[64];
#ifdef OAE_TOUCH_DEMO
        label(120,80,"SIMULATOR");
        label(120,102,"NO MOUNT",1);
#else
        char versionText[9]={};
        if(online && (seenPages&8)) memcpy(versionText,values[3],8);
        snprintf(info,sizeof info,"%s %s",tr("MOUNT"),versionText[0]?versionText:"--");
        label(120,80,info);
        snprintf(info,sizeof info,"I2C %s",tr(online?"CONNECTED":"OFFLINE"));
        label(120,102,info,1);
#endif
        snprintf(info,sizeof info,language?"I2C %02X / 0x%02X":"LINK %02X  /  ADDRESS 0x%02X",unsigned(version),unsigned(address));
        label(120,120,info,1);
        label(120,142,!online?"GPS --":state.flags&Fix?"GPS  FIX":state.flags&Receiver?"GPS  NO FIX":"NO GPS DATA");
        snprintf(info,sizeof info,"%s %s",tr("LEVEL"),!online?"--":state.flags&LevelOK?"OK":tr("NO DATA"));
        label(120,166,info);
    }
    keyLabel(backKey,"BACK",false,2);
}
void arrows() {
    for(int side=-1;side<=1;side+=2) {
        uint16_t color=side==arrowFlash?pressedColor:red;
        for(int dy=-46;dy<=46;++dy) {
            for(int r=94;r<=117;++r)
                if(arrowPixel(r,dy)) screen.drawPixel(120+side*r,120+dy,color);
        }
        // Black chevron points toward the rim.
        for(int dy=-8;dy<=8;++dy) {
            int x=120+side*(112-abs(dy)*3/4);
            screen.drawFastHLine(x-2,120+dy,5,0);
        }
    }
}
uint8_t motorAction(Region area,bool eq) {
    switch(area) {
        case North: return eq?DecPlus:AltPlus;
        case South: return eq?DecMinus:AltMinus;
        case West: return eq?RaMinus:AzMinus;
        case East: return eq?RaPlus:AzPlus;
        case TrackingKey: return state.flags&Tracking?TrackOff:TrackOn;
        case ParkKey: return ParkMount;
        case SetKey: return Mark;
        case GoKey: return ReturnHome;
        default: return Idle;
    }
}
void drawMotor(bool eq) {
    // Draw directly into the 240-wide canvas with the same function as input.
    uint16_t colors[GoKey+1]={};
    Region pressed=showPress?region(originX,originY,eq):Outside;
    for(int i=Center;i<=GoKey;++i) {
        uint8_t op=motorAction(Region(i),eq);
        bool active=i==Center || (op!=Idle && op==command) || (i==TrackingKey && (state.flags&Tracking));
        colors[i]=i==pressed?pressedColor:active?red:i>=TrackingKey?edge:fill;
    }
    uint16_t *pixels=screen.getBuffer();
    for(int y=4;y<=236;++y)
        for(int x=4;x<=236;++x) pixels[y*240+x]=colors[region(x,y,eq)];
    auto caption=[&](Region area,int x,int y,const char *text,int size=2) {
        int limit=area==Center?48:area==TrackingKey?51:area>=ParkKey?52:160;
        label(x,y,text,size,(area==pressed || colors[area]==red)?0:red,limit);
    };
    // Inset black keyline on the octagonal STOP target.
    for(int dy=-28;dy<=28;++dy)
        for(int dx=-28;dx<=28;++dx)
            if(octagon(dx,dy,28) && !octagon(dx,dy,26))
                screen.drawPixel(120+dx,120+dy,0);
    caption(Center,120,120,"STOP");
    caption(North,120,eq?65:56,eq?"DEC^":"ALT^",3);
    caption(South,120,eq?170:184,eq?"DECv":"ALTv",3);
    caption(West,56,120,eq?"<RA":"<AZ",3);
    caption(East,184,120,eq?"RA>":"AZ>",3);
    if(eq) {
        caption(TrackingKey,98,19,"TRK");
        caption(TrackingKey,87,33,state.flags&Tracking?"STOP":"START");
        caption(ParkKey,151,26,"PARK");
        caption(SetKey,89,200,"SET"); caption(SetKey,89,216,"HOME");
        caption(GoKey,151,200,"GO"); caption(GoKey,151,216,"HOME");
    } else {
        char b[48]={};
        if(seenPages&4) snprintf(b,sizeof b,"ALT %ld  AZ %ld",long(values[2][0]),long(values[2][1]));
        caption(South,120,205,b,1);
        caption(North,120,31,state.flags&Remote?"USB ACTIVE":state.flags&Moving?"MOVING":
              state.flags&Tracking?"TRACKING":"IDLE",1);
    }
}
void drawTime() {
    char text[32];
    int offset=state.offset*60;
    const bool synced=state.flags&Synced;
    label(120,24,"LOCAL TIME",1);
    static const char *const months[]={"JAN","FEB","MAR","APR","MAY","JUN",
                                       "JUL","AUG","SEP","OCT","NOV","DEC"};
    if(language && state.month>=1 && state.month<=12)
        snprintf(text,sizeof text,"20%02u-%02u-%02u",state.year,state.month,state.day);
    else if(state.month>=1 && state.month<=12)
        snprintf(text,sizeof text,"%02u %s 20%02u",state.day,months[state.month-1],state.year);
    else strcpy(text,"-- --- ----");
    label(120,46,text);

    bool pressed=showPress && hit(localClock);
    if(pressed) screen.fillRoundRect(localClock.x-localClock.w/2,localClock.y-localClock.h/2,
                                     localClock.w,localClock.h,10,pressedColor);
    uint16_t color=pressed?0:red;
    snprintf(text,sizeof text,"%02d:%02u",displayHour(state.hour,prefs.twelveHour),state.minute);
    label(104,87,text,5,color);
    snprintf(text,sizeof text,"%02u",state.second);
    if(!prefs.twelveHour) {
        screen.fillRect(181,82,2,2,color);
        screen.fillRect(181,89,2,2,color);
    }
    label(197,prefs.twelveHour?77:87,text,2,color);
    if(prefs.twelveHour) label(197,96,state.hour<12?"AM":"PM",2,color);

    if(synced && state.zone<sizeof(Civil::labels)/sizeof(Civil::labels[0])) {
        const auto &tz=Civil::labels[state.zone];
        offset=tz.minutes;
        if(!state.zone) label(120,126,"UTC ONLY");
        else {
            const bool named=tz.name[0]!='+' && tz.name[0]!='-';
            int minutes=abs(offset)%60;
            if(minutes) snprintf(text,sizeof text,"%c%d:%02d",offset<0?'-':'+',abs(offset)/60,minutes);
            else snprintf(text,sizeof text,"%+d",offset/60);
            char line[32];
            snprintf(line,sizeof line,language?"%s%sUTC %s":"%s%sUTC Offset %s",named?tz.name:"",named?" ":"",text);
            if(PanelFont::width(line,2)<=180) {
                label(120,126,line);
            } else {
                // Long zones and fractional offsets need a second line.
                label(120,117,language?"UTC":"UTC Offset");
                snprintf(line,sizeof line,"%s%s%s",named?tz.name:"",named?" ":"",text);
                label(120,136,line);
            }
        }
    } else label(120,126,"MOUNT TIME");
    screen.drawFastHLine(55,146,131,edge);
    int local=state.hour*3600+state.minute*60+state.second;
    char utc[24]; clockText(utc,local-offset*60);
    snprintf(text,sizeof text,"UTC %s",utc);
    label(120,168,text);
    label(120,202,synced?"CLOCK SYNCED":"NOT SYNCED",1);
}

void drawGPS() {
    char text[32];
    bool fixed=state.flags&Fix;
    label(120,25,fixed?"GPS  FIX":"GPS  NO FIX",2,red,122);
    const uint8_t view=(seenPages&1) && (state.flags&Receiver) && millis()-viewAt<2000
        ? viewCount(values[0][0]) : 255;
    char visible[48];
    char count[5]="--";
    if(view!=255) snprintf(count,sizeof count,"%u",unsigned(view));
    snprintf(visible,sizeof visible,"%s %s",count,tr("IN VIEW"));
    strcpy(count,"--");
    if(state.satellites!=255) snprintf(count,sizeof count,"%u",unsigned(state.satellites));
    snprintf(text,sizeof text,"%s %s",count,tr("USED"));
    int left=language?LanguageFont::width(visible,language,false):PanelFont::width(visible,2);
    int right=language?LanguageFont::width(text,language,false):PanelFont::width(text,2);
    const int size=left+right<=165?2:1;
    if(size==1) {
        left=language?LanguageFont::width(visible,language,true):strlen(visible)*6;
        right=language?LanguageFont::width(text,language,true):strlen(text)*6;
    }
    if(language && left+right>165) {
        left=165*left/(left+right);
        right=165-left;
    }
    const int divider=120+(left-right)/2;
    label(divider-6-left/2,51,visible,size,red,left);
    screen.drawFastVLine(divider,43,16,edge);
    label(divider+6+right/2,51,text,size,red,right);
    screen.drawFastHLine(47,70,147,edge);
    bool stored=panelSite.source==Site::MountSite;
    if(panelSite.source!=Site::Empty && !(fixed && stored)) {
        if(!fixed) {
            screen.fillRect(62,61,116,18,0);
            label(120,70,stored?"MOUNT SITE":"LAST FIX",2,red,108);
        }
        label(120,90,"LATITUDE");
        snprintf(text,sizeof text,"%.*f %c",stored?2:5,fabs(panelSite.lat/100000.),panelSite.lat<0?'S':'N');
        label(120,111,text,PanelFont::Coordinate);
        label(120,137,"LONGITUDE");
        snprintf(text,sizeof text,"%.*f %c",stored?2:5,fabs(panelSite.lon/100000.),panelSite.lon<0?'W':'E');
        label(120,158,text,PanelFont::Coordinate);
    } else {
        label(120,111,fixed?"READING SITE":state.flags&Receiver?"SEARCHING":"NO GPS DATA");
        label(120,139,state.flags&Synced?"CLOCK SYNCED":"NOT SYNCED");
    }
    keyLabel(syncKey,"SYNC GPS",false,2);
}

uint32_t holdTime(uint8_t op) {
    return jog(op)?200U:op==ParkMount?2000U:1000U;
}
const char *holdHint(uint8_t op) {
    return op==ParkMount?"PARK  2 SEC":"HOLD 1 SEC";
}
void draw() {
    screen.fillScreen(0);
    if(page==TimePage || page==GpsPage || (!online && page==Level)) {
        screen.drawCircle(120,120,118,edge);
        if(!online) label(120,19,titles[page],1);
    }
    if(page==Settings) {
        drawSettings();
    } else if(!online) {
        label(120,100,"NO MOUNT");
        label(120,125,"CHECK I2C LINK",1);
        label(120,148,"TAP SIDE ARROWS",1);
        if(down) screen.drawCircle(originX,originY,9,red);
    } else if(page==TimePage) {
        drawTime();
    } else if(page==GpsPage) {
        drawGPS();
    } else if(page==Level) {
        drawLevel();
        if(!levelBusy()) keyLabel(levelAction,"ZERO LEVEL",false,2);
        else {
            screen.fillRect(65,193,110,19,0);
            label(120,202,state.flags&Moving?"MOVING":"TRACKING",2,red,108);
        }
    } else if(motorPage(page)) drawMotor(page==Equatorial);
    if(!motorPage(page))
        for(int i=0;i<Count;i++) screen.fillCircle(120-(Count-1)*6+i*12,230,2,i==page?red:edge);
    arrows();
    if(page==Level && online) drawBubble();
    // Keep the center STOP exposed. Result banners never accept slew touches.
    bool holding=down && !blocked && !sent && !dragged && online &&
                 control()!=Idle && !jog(control());
#ifdef OAE_TOUCH_DEMO
    if(holding && control()==Calibrate) holding=false;
#endif
    if(holding || notice) {
        int y=motorPage(page)?70:120;
        screen.fillRoundRect(26,y-18,188,36,9,holding?edge:red);
        label(120,y-2,holding?holdHint(control()):notice,2,holding?red:0);
        if(holding) {
            int extent=min(168,int((millis()-started)*168/holdTime(control())));
            screen.fillRect(36,y+9,168,5,0);
            screen.fillRect(36,y+9,extent,5,pressedColor);
        }
    }
    lcd.drawRGBBitmap(0,0,screen.getBuffer(),240,240);
}
bool stopHit() {
    return motorPage(page) && region(originX,originY,page==Equatorial)==Center;
}
uint8_t control() {
    if(motorPage(page)) {
        bool eq=page==Equatorial;
        return motorAction(region(originX,originY,eq),eq);
    }
    if(page==GpsPage && hit(syncKey)) return SyncGPS;
    if(page==Level && !levelBusy() && hit(levelAction)) return Calibrate;
    return Idle;
}
void changePage(int delta) {
    showPress=false;
    menu=MainMenu;
    page=(page+Count+delta)%Count;
    if(page==Level) resetLevel();
    notice=nullptr; dirty=true;
}
void issue(uint8_t op,uint32_t now) {
#ifdef OAE_PHONE
    phoneRequest={}; // Local presses never inherit a previous phone sequence.
#endif
    do { ++sequence; } while(sequence==state.ack);
    requested=now; command=op; sent=true; dirty=true; notice=nullptr;
}
int lastX=0,lastY=0;
void updatePower(uint32_t now) {
#ifdef OAE_PHONE
    if(Phone::panelPairingOpen()) { lastInput=now; return; }
#endif
    if(powerState==PanelPrefs::Asleep) return;
    auto next=prefs.power(now-lastInput,online && (state.flags&Tracking));
    if(next==powerState) return;
    powerState=next;
    backlight(next==PanelPrefs::Asleep?0:next==PanelPrefs::Dimmed?4:levels[prefs.brightness]);
    dirty=true;
}
void input(uint32_t now) {
    // Keep brief taps visible for at least one complete display refresh.
    if(now-started>=180 && (arrowFlash || (showPress && !down))) {
        arrowFlash=0; showPress=false; dirty=true;
    }
    int x=0,y=0;
    int contact=Pad::sample(x,y);
    if(contact>0) Panel::orientTouch(x,y);
    if(contact<0) {
        showPress=false; dirty=down || dirty;
        if(jog(command)) command=Idle;
        blocked=true; down=false;
        return;
    }
    if(!contact) {
        if(jog(command)) {command=Idle; dirty=true;}
        if(down) {
            dirty=true;
            if(now-started>=180) showPress=false;
        }
        if(down && !blocked && !sent) {
            int dx=lastX-originX,dy=lastY-originY;
            if(abs(dx)>55 && abs(dx)>abs(dy)) {
                changePage(dx<0?1:-1);
            } else if(!dragged && abs(dx)<16 && abs(dy)<16) {
#ifdef OAE_TOUCH_DEMO
                if(online && control()==Calibrate) issue(Calibrate,now);
                else if(page==Level && !hit(levelAction) && hypotf(originX-120,originY-120)<=118) {
                    demo.tilt(originX,originY);
                    resetLevel(); dirty=true;
                }
#endif
                if(online && !sent && control()!=Idle && !jog(control())) message(holdHint(control()),now);
                if(page==TimePage && online && hit(localClock)) {
                    prefs.twelveHour=!prefs.twelveHour;
                    savePrefs(now);
                } else if(page==Settings) settingsTap(now);
            }
        }
        blocked=false; down=false;
        updatePower(now);
        return;
    }
    lastInput=now;
    if(blocked) return;
    if(!down) {
        showPress=true; arrowFlash=0; dirty=true;
        down=true; sent=false; dragged=false; started=now; originX=x; originY=y;
        auto previous=powerState;
        if(previous!=PanelPrefs::Awake) {
            powerState=PanelPrefs::Awake;
            backlight(levels[prefs.brightness]);
        }
        // A blind wake tap cannot move an axis or stop a tracking session.
        if(previous!=PanelPrefs::Asleep && online && stopHit()) {issue(Halt,now); return;}
        if(previous!=PanelPrefs::Awake || command!=Idle) {showPress=false; blocked=true;return;}
        if(page==Level && levelBusy() && hit(levelAction)) {
            blocked=true; showPress=false; return;
        }
        int direction=arrow(x,y);
        if(direction) {changePage(direction); arrowFlash=direction; blocked=true; down=false; return;}
        if(notice && motorPage(page) && y>=52 && y<=88 && x>=26 && x<214) {
            notice=nullptr; showPress=false; blocked=true; return;
        }
        notice=nullptr;
    }
    lastX=x; lastY=y;
    if(abs(x-originX)>16 || abs(y-originY)>16 ||
       (motorPage(page) && region(x,y,page==Equatorial)!=region(originX,originY,page==Equatorial))) {
        if(jog(command)) {command=Idle;dirty=true;}
        // A swipe may cross a button but must never activate it.
        if(!dragged) {showPress=false; dirty=true;}
        dragged=true;
        return;
    }
    if(!online || sent || dragged) return;
    uint8_t op=control();
#ifdef OAE_TOUCH_DEMO
    // Simulated zero runs on release so swipes cannot calibrate the dial.
    if(op==Calibrate) return;
#endif
    if(op!=Idle && now-started>=holdTime(op)) issue(op,now);
}
} // namespace

void setup() {
    SPI.begin(6,-1,7,10);
    lcd.begin(40000000);
    lcd.setRotation(Panel::rotation);
    lcd.fillScreen(0);
    if(!screen.getBuffer()) {lcd.fillScreen(red);return;}
    screen.setTextWrap(false);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcAttach(3,5000,8);
#else
    ledcSetup(0,5000,8);
    ledcAttachPin(3,0);
#endif
    storageReady=storage.begin("oah-panel",false);
    if(storageReady) {
        prefs.load(storage.getUInt("options",prefs.pack()));
        uint8_t saved=storage.getUChar("language",0);
        if(PanelText::validLanguage(saved)) language=saved;
    }
#ifdef OAE_PHONE
    Phone::setLanguage(language);
#endif
    lastInput=millis();
    backlight(levels[prefs.brightness]);
    Pad::begin();
#ifndef OAE_TOUCH_DEMO
#ifdef OAE_C3_OTA
    ScreenOta::begin();
#endif
    Wire.onReceive(receive);
    // A warm restart can overlap a sensor transaction. The C3 slave
    // driver rejects a busy bus, so retry after a quiet interval.
    pinMode(20,INPUT_PULLUP);
    pinMode(21,INPUT_PULLUP);
    for(unsigned attempt=0;attempt<100;++attempt) {
        if(digitalRead(20) && digitalRead(21) &&
           Wire.begin(TouchLink::address,20,21,50000U)) break;
        delay(17+attempt%13);
    }
#endif
}
void loop() {
    if(!screen.getBuffer()) {delay(100);return;}
#ifdef OAE_C3_OTA
    static bool updating=false;
    if(ScreenOta::tick()) {
        if(!updating) {
#ifdef OAE_PHONE
            Phone::suspend(); phoneRequest={};
#endif
            updating=true; command=Idle; down=false; blocked=true;
            backlight(levels[prefs.brightness]);
            screen.fillScreen(0);
            label(120,120,"UPDATING",2);
            lcd.drawRGBBitmap(0,0,screen.getBuffer(),240,240);
        }
        return;
    }
    if(updating) {updating=false; dirty=true; online=false;}
#endif
    uint32_t now=millis();
    updateLink(now);
    input(now);
#ifdef OAE_PHONE
    const bool linked=online && Phone::connected();
    if(Phone::panelPairingOpen() && (linked || !online || page!=Settings ||
       menu!=BluetoothMenu || powerState==PanelPrefs::Asleep || !Phone::remaining()))
        Phone::setPairing(false);
    // One phone press publishes one bounded slew until its first acknowledgement.
    // Never synthesize a held touch or renew a slew from a stale BLE write.
    static uint8_t pulse=Idle;
    static uint32_t pulseAt=0;
    if(!linked || down || state.ack==sequence || now-pulseAt>=180 ||
       (state.flags&(Tracking|Remote|Moving))) pulse=Idle;
    PhoneData next;
    if(online) Phone::details(state,values,seenPages,prefs);
    if(Phone::tick(online,state,next) && linked) {
        uint8_t op=Phone::action(next,state);
        if(op==Halt || (!down && command==Idle && op!=Idle)) {
            pulse=jog(op)?op:Idle;
            pulseAt=now;
            issue(op,now);
            phoneRequest=next;
            sequence=next.id;
            lastInput=now;
        } else if(!down && command==Idle && next.mode==Phone::languageMode) {
            bool ok=saveLanguage(next.latitude);
            if(ok && menu==LanguageMenu) languagePage=language/4;
            Phone::r.prefAck=next.id;
            Phone::r.prefResult=ok?Done:Invalid;
        } else if(!down && command==Idle && next.mode>=64 && next.mode<=Phone::unitsMode) {
            PanelPrefs changed=prefs;
            const bool unitsOnly=next.mode==Phone::unitsMode;
            bool ok=Phone::change(changed,next.mode,next.latitude) &&
                ((unitsOnly && changed.metric==prefs.metric) ||
                 (storageReady && storage.putUInt("options",changed.pack())==sizeof(uint32_t)));
            if(ok) {
                prefs=changed;
                if(unitsOnly) {
                    // Preserve edits and keep a sleeping screen dark during reconnect.
                    if(menu==RadiusMenu) radiusDraft.metric=prefs.metric;
                } else {
                    if(next.mode==70 && menu==RadiusMenu) menu=MountMenu;
                    lastInput=now;
                    powerState=PanelPrefs::Awake;
                    backlight(levels[prefs.brightness]);
                }
                dirty=true;
            }
            Phone::r.prefAck=next.id;
            Phone::r.prefResult=ok?Done:Invalid;
        }
    }
    if(pulse!=Idle) command=pulse;
    // Cancel unsent phone actions on loss of the authenticated connection.
    if(!linked && command!=Halt && command!=Idle && sequence==phoneRequest.id &&
       phoneRequest.mode!=0) command=Idle;
    if(!linked) phoneRequest={};
#endif
    publish(now);
    if(powerState!=PanelPrefs::Asleep && (dirty || now-lastFrame>=100)) {
        draw(); dirty=false; lastFrame=now;
    }
    delay(5);
}
