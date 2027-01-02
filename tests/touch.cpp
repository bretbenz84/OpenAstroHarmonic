// Exercise the actual mount command dispatcher with a simulated bus and axes.
#include <cassert>
#include <initializer_list>
#include "../firmware/touch/src/PanelReply.hpp"
#include <cmath>
#include <cstring>
#include <cstdio>
#include "../firmware/esp32/src/Types.hpp"
#include "../firmware/esp32/src/TouchLink.hpp"
using namespace TouchLink;
using std::isfinite;

static uint32_t now=0,lastGpsByteMs=0;
static bool gpsByteSeen=false,inNorthernHemisphere=true;
static uint32_t millis() {return now;}
struct DayTime {
    int h,m,s;
    DayTime(int hour=0,int minute=0,int second=0):h(hour),m(minute),s(second){}
    int getHours(){return h;}
    int getMinutes(){return m;}
    int getSeconds(){return s;}
    int getTotalSeconds(){return h*3600+m*60+s;}
    float getTotalDegrees(){return 0;}
};
struct Date {int year,month,day;};
struct Sensor {
    bool fresh=false;
    int age(){return fresh?0:5000;}
    bool isValid(){return fresh;}
    int year(){return 2028;}
    int month(){return 3;}
    int day(){return 1;}
    int hour(){return 2;}
    int minute(){return 33;}
    int second(){return 5;}
    int value(){return 8;}
    double lat(){return 38.58;}
    double lng(){return -121.49;}
};
struct GPS {Sensor location,date,time,satellites;} gps;
struct Angles {float pitchAngle,rollAngle;};
namespace Gyro {
    Angles angles={NAN,NAN};
    Angles getCurrentAngles(){return angles;}
}
constexpr int TRACKING=16;
struct MountSim {
    int syncCount=0,offset=0,marks=0,homes=0,stops=0,jogs=0,parks=0;
    long delta=0;
    DayTime clock;
    Date date={2027,1,1};
    StepperAxis last=RA_STEPS;
    bool moving=false,tracking=false;
    float pitch=0,roll=0;
    bool isGuiding(){return false;}
    bool isFindingHome(){return false;}
    bool isSlewingRAorDEC(){return moving;}
    bool isRunningAZ(){return false;}
    bool isRunningALT(){return false;}
    bool isSlewingTRK(){return tracking;}
    bool isAxisRunning(StepperAxis a){return moving && a==last;}
    void stopSlewing(int){tracking=false;}
    void startSlewing(int){tracking=true;}
    bool coarse=false;
    void panelJog(StepperAxis axis,long steps,bool fast){coarse=fast;last=axis; delta=steps; moving=true; ++jogs;}
    void panelStop(){moving=tracking=false; ++stops;}
    void panelHome(){++homes;}
    bool parking=false,complete=false;
    bool isParking(){return parking;}
    bool panelParkComplete(){return complete;}
    void park(){++parks; tracking=false;}
    void setHome(bool){++marks;}
    void setLocalStartDate(int y,int m,int d){date={y,m,d};}
    void setLocalStartTime(DayTime t){clock=t;++syncCount;}
    void setLocalUtcOffset(int h){offset=h;}
    void setLatitude(double){}
    void setLongitude(double){}
    void setPitchCalibrationAngle(float v){pitch=v;}
    void setRollCalibrationAngle(float v){roll=v;}
    float getPitchCalibrationAngle(){return pitch;}
    float getRollCalibrationAngle(){return roll;}
    int getLocalUtcOffset(){return offset;}
    DayTime getLocalTime(){return clock;}
    Date getLocalDate(){return date;}
    DayTime currentRA(){return {};}
    DayTime currentDEC(){return {};}
    int getCurrentStepperPosition(StepperAxis){return 0;}
} mount;
Status statusPacket={};
Request reply={};
namespace Gyro {
void postPanel(const Status &packet) {
    statusPacket=packet;
    assert(valid(statusPacket));
}
bool ready=true;
bool takePanel(Request &packet) {
    if(!ready) return false;
    packet=reply;
    return true;
}
}
struct EEPROMStore {
    static bool readSavedSite(int16_t &lat,int16_t &lon) {
        lat=-3387; lon=15121;
        return true;
    }
};
static int gpsInView(int32_t &age){age=0; return 3;}
#include "../firmware/esp32/src/TouchController.hpp"

void send(Action op,uint8_t id=1,uint8_t rate=0) {
    reply={}; reply.token=statusPacket.token; reply.tag=version;
    reply.id=id; reply.action=op; reply.rate=rate;
    reply.crc=checksum(reply);
    now+=50;
    Panel::tick();
}
int main() {
    for(int ra:{0,43199,86399}) {
        for(int n=0;n<255;++n) {
            assert(viewCount(withView(ra,n))==n);
            assert((withView(ra,n)&0x1ffff)==ra);
        }
        assert(viewCount(ra)==255 && viewCount(withView(ra,-1))==255);
    }
    Request sample={}; sample.token=17; sample.tag=version;
    sample.id=3; sample.action=RaPlus; sample.rate=2;
    sample.crc=checksum(sample);
    auto prepared=PanelReply::prepare(sample,18,45,true);
    assert(valid(prepared) && prepared.token==18 && prepared.action==RaPlus && prepared.id==3 && prepared.rate==2);
    assert(!valid(PanelReply::prepare(sample,18,131,true)));
    assert(!valid(PanelReply::prepare(sample,18,20,false)));
    assert(!valid(PanelReply::prepare(sample,19,45,true)));
    sample.crc^=1;
    assert(!valid(PanelReply::prepare(sample,18,45,true)));
    assert(coarseSpan(0,5000,5000)==118);
    assert(coarseSpan(5000,5000,5000)==3126);
    assert(coarseSpan(-5000,5000,5000)==3126);
    assert(coarseSpan(0,5000,0)==0);
    for(int v=0;v<=5000;v+=250) {
        long span=coarseSpan(v,5000,5000);
        assert(span>v*v/10000+v/10 && span<=3126);
    }
    send(Idle);
    Site site;
    site.update(statusPacket);
    assert(site.source==Site::MountSite && site.lat==-3387000 && site.lon==15121000);
    assert(!(statusPacket.flags&(Fix|Synced)) && !mount.syncCount);
    send(Idle);
    send(ReturnHome);
    assert(statusPacket.page==3);
    char reported[9]={};
    memcpy(reported,&statusPacket.a,4);
    memcpy(reported+4,&statusPacket.b,4);
    assert(!strcmp(reported,&VERSION[1]));
    assert(statusPacket.result==Done && mount.homes==1 && !mount.marks);
    send(Idle); send(SyncGPS);
    assert(statusPacket.result==NeedFix);
    gps.time.fresh=gps.location.fresh=gps.date.fresh=true;
    mount.tracking=true; send(Idle); assert(!mount.syncCount);
    mount.tracking=false; Panel::referenced=true; send(Idle); assert(!mount.syncCount);
    Panel::referenced=false; send(Idle);
    assert((statusPacket.flags&Synced) && mount.syncCount==1 && mount.offset==-8);
    gps.location.fresh=false; send(Idle);
    gps.location.fresh=true; send(Idle); assert(mount.syncCount==1);
    send(SyncGPS); assert(mount.syncCount==2);
    assert(statusPacket.flags&Synced);
    assert(mount.date.month==2 && mount.date.day==29 && mount.clock.h==18);
    int year=2026,month=12,day=31;
    shiftDate(year,month,day,1);
    assert(year==2027 && month==1 && day==1);
    shiftDate(year,month,day,-1);
    assert(year==2026 && month==12 && day==31);
    send(Idle); send(TrackOn);
    assert(statusPacket.result==Done && mount.tracking && !Panel::referenced);
    send(Idle); send(TrackOff);
    assert(statusPacket.result==Done && !mount.tracking && !Panel::referenced);
    send(Idle); send(ParkMount); assert(statusPacket.result==Done && mount.parks==1 && !mount.marks);
    send(Idle); send(ReturnHome); assert(statusPacket.result==Done && mount.homes==2 && !mount.marks);
    send(Idle); send(Mark); send(Mark);
    assert(mount.marks==1 && (statusPacket.flags&Referenced));
    send(Idle); send(ReturnHome); send(Idle); send(ParkMount);
    assert(mount.homes==3 && mount.parks==2);
    send(Idle); send(TrackOn); send(Idle); send(RaPlus);
    assert(statusPacket.result==StopTracking && !mount.jogs);
    send(Idle); send(TrackOff);
    StepperAxis axes[]={RA_STEPS,DEC_STEPS,ALTITUDE_STEPS,AZIMUTH_STEPS};
    send(Idle);
    Gyro::ready=false;
    const auto outstanding=statusPacket.token;
    send(RaPlus,11,2);
    assert(statusPacket.token==outstanding && !mount.moving);
    Gyro::ready=true;
    now+=22; Panel::tick();
    assert(mount.moving && statusPacket.ack==11);
    send(Idle); assert(!mount.moving);
    Gyro::ready=false;
    send(DecPlus,12,2);
    Gyro::ready=true;
    now+=41; Panel::tick();
    assert(!mount.moving && statusPacket.ack!=12);
    const int eq[]={6,20,48},adj[]={2,5,10};
    for(int rate=0;rate<3;++rate) for(int i=0;i<8;++i) {
        send(Idle); send(Action(RaMinus+i),2,rate);
        assert(mount.coarse==(i<4 && rate==2));
        assert(mount.last==axes[i/2] && mount.delta==(i%2?1:-1)*(i<4?eq[rate]:adj[rate]));
        send(Idle); assert(!mount.moving);
    }
    send(RaPlus,2,3); assert(!mount.moving);
    send(Idle); send(DecPlus); int n=mount.jogs;
    send(DecPlus); assert(mount.jogs==n+1);
    reply.crc^=1;
    now+=50; Panel::tick(); // corrupt
    reply.crc^=1;
    now+=50; Panel::tick(); // stale token
    assert(mount.jogs==n+1);
    now+=121; Panel::tick();
    assert(!mount.moving);
    send(DecPlus); assert(!mount.moving);
    send(Idle); send(AzPlus);
    Panel::serialActivity(":GX"); assert(!mount.moving);
    send(Idle); send(Mark); assert(statusPacket.result==Busy && mount.marks==1);
    mount.moving=true; send(Halt); assert(!mount.moving);
    now+=2100; send(Idle); send(Idle); send(Calibrate);
    assert(statusPacket.result==NeedLevel);
    Gyro::angles={1,-2}; send(Idle); send(Calibrate);
    assert(mount.pitch==1 && mount.roll==-2 && statusPacket.pitch==0 && statusPacket.roll==0);
    send(Idle); send(SyncGPS); assert(!(statusPacket.flags&Referenced));
    send(Idle);
    for(int i=0;i<205;++i) send(AltPlus);
    assert(!mount.moving);
    Gate gate;
    Request r={}; r.token=1; r.tag=version; r.id=1; r.action=Idle;
    r.crc=checksum(r); gate.accept(r,1,0xffffff00u);
    r.action=RaPlus; r.crc=checksum(r);
    assert(gate.accept(r,1,0xfffffffeu));
    assert(!gate.expired(50) && gate.expired(220));
    Panel::synced=false; Panel::referenced=false;
    int before=mount.syncCount;
    const char *queries[]={":GVP",":GVN",":GX",":GL",":GC",":GG",":XGM",":XUP",":XUT",":XUI",":XUC",
        ":XLGD",":XLGP",":XLGY",":XLGR",":D",":Fp",":FB",":gD",":gV",":gR",":gI",":gM",":gB",":gS",":gH",":gE",": G X "};
    const char *controls[]={":SC01/01/24",":SL00:00:00",":SG+08",":St+37*00",":gT",":gT1000",":MS",":SHP",":XLSR1",":FP5",":Q",":I",":unknown"};
    for(auto cmd:controls) assert(!Panel::preservesAutoSync(cmd));
    gps.location.fresh=false;
    for(auto cmd:queries) {
        Panel::serialActivity(cmd); send(Idle);
        assert(Panel::remote() && !strcmp(Panel::syncState(),"ARMED#"));
    }
    gps.location.fresh=true;
    mount.tracking=true; Panel::serialActivity(":gD"); send(Idle);
    assert(mount.syncCount==before);
    mount.tracking=false; Panel::serialActivity(":GX"); send(Idle);
    assert(mount.syncCount==before+1 && !strcmp(Panel::syncState(),"SYNCED#"));
    Panel::serialActivity(":GL"); send(Idle); send(RaPlus);
    assert(mount.syncCount==before+1 && statusPacket.result==Busy && !mount.moving);
    Panel::synced=false; before=mount.syncCount;
    Panel::serialActivity(":SL00:00:00"); Panel::serialActivity(":GX");
    assert(!strcmp(Panel::syncState(),"DESKTOP#"));
    now+=3000; send(Idle); send(Idle);
    assert(mount.syncCount==before);
    send(SyncGPS); assert(mount.syncCount==before+1);
#ifdef OAE_PHONE
    Panel::referenced=true;
    mount.tracking=true;
    Request park={};
    park.id=park.phone.id=42;
    park.phone.mode=36; park.action=ParkMount;
    park.phone.challenge=Panel::token;
    const int count=mount.parks;
    assert(Panel::execute(park,false)==Busy); // desktop lock
    Panel::desktopControl=false;
    Panel::referenced=false;
    Request home=park;
    home.action=ReturnHome; home.phone.mode=35;
    assert(Panel::execute(home,false)==StopTracking);
    mount.tracking=false;
    const int homes=mount.homes, marks=mount.marks;
    assert(Panel::execute(home,false)==Done && mount.homes==homes+1);
    assert(!Panel::referenced && mount.marks==marks);
    mount.tracking=true;
    mount.moving=true;
    assert(Panel::execute(park,false)==Busy);
    mount.moving=false;
    --park.phone.id;
    assert(Panel::execute(park,false)==Invalid);
    ++park.phone.id;
    assert(mount.parks==count && Panel::execute(park,false)==Done);
    assert(!mount.tracking && mount.parks==count+1);
    auto phase=[](){
        Status s;
        do {s=Panel::telemetry();} while(s.page!=0);
        return parkState(s.a);
    };
    mount.parking=true; assert(phase()==ParkingNow);
    mount.parking=false; assert(phase()==NotParked);
    mount.complete=true; assert(phase()==ParkComplete);
    mount.tracking=true; assert(phase()==NotParked);
#endif
    puts("Touch controller tests passed");
}
