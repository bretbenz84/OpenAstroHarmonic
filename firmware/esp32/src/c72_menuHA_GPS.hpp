#pragma once

#include "../Configuration.hpp"
#include "EPROMStore.hpp"

#if USE_GPS == 1

    #if DEBUG_LEVEL & DEBUG_GPS
char gpsBuf[256];
int gpsBufPos = 0;
    #endif

static TinyGPSCustom gpsViewGP(gps, "GPGSV", 3);
static TinyGPSCustom gpsViewGN(gps, "GNGSV", 3);
static uint32_t lastGpsByteMs = 0;
static uint32_t lastGpsSentenceMs = 0;
static uint32_t gpsStarts = 0;
static bool gpsByteSeen = false;
static bool gpsSentenceSeen = false;

#if GPS_ATGM336H
#include "GpsCasic.hpp"
#else
// Explicit UBX-MON-VER poll only. No configuration writes or blocking waits.
static struct {
    bool active;
    uint32_t started;
    uint16_t pos, len;
    uint8_t a, b;
    char sw[31], hw[11];
    const char *status;
} verPoll = {};

static void checkVersionTimeout()
{
    if (verPoll.active && millis() - verPoll.started >= 3000UL)
    {
        verPoll.active = false;
        verPoll.status = "TIMEOUT";
    }
}

String gpsVersionPoll(bool start)
{
    checkVersionTimeout();
    if (start && !verPoll.active)
    {
        static const uint8_t request[] = {0xb5,0x62,0x0a,0x04,0,0,0x0e,0x34};
        verPoll = {};
        verPoll.started = millis();
        verPoll.active = GPS_SERIAL_PORT.write(request, sizeof(request)) == sizeof(request);
        verPoll.status = verPoll.active ? "WAIT" : "WRITE_ERROR";
    }
    String out = "VER,";
    out += verPoll.status ? verPoll.status : "IDLE";
    if (verPoll.status && !strcmp(verPoll.status, "OK"))
    {
        out += ",";
        out += verPoll.sw;
        out += ",";
        out += verPoll.hw;
    }
    return out + "#";
}

static bool versionByte(uint8_t v)
{
    checkVersionTimeout();
    auto &q = verPoll;
    if (!q.active)
        return false;
    const uint16_t i = q.pos;
    static const uint8_t header[] = {0xb5,0x62,0x0a,0x04};
    if (i < 4 && v != header[i])
    {
        q.pos = v == 0xb5 ? 1 : 0;
        return q.pos != 0;
    }
    if (i == 2)
        q.a = q.b = 0;
    if (i == 4)
        q.len = v;
    if (i == 5)
    {
        q.len |= uint16_t(v) << 8;
        if (q.len < 40 || q.len > 1024)
        {
            q.pos = 0;
            return true;
        }
    }
    if (i >= 2 && i < 6 + q.len)
    {
        q.a += v;
        q.b += q.a;
        char c = (v >= 32 && v <= 126 && v != '#' && v != ',') ? char(v) : 0;
        if (i >= 6 && i < 36)
            q.sw[i-6] = c;
        else if (i >= 36 && i < 46)
            q.hw[i-36] = c;
    }
    if (i == 6 + q.len)
    {
        if (v != q.a)
        {
            q.pos = 0;
            return true;
        }
    }
    else if (i == 7 + q.len)
    {
        if (v == q.b)
        {
            q.active = false;
            q.status = "OK";
        }
        q.pos = 0;
        return true;
    }
    ++q.pos;
    return true;
}

// Explicit UBX-AID-INI only. No site, clock, configuration or flash writes.
// :gA + 12 ECEF bytes (signed LE centimetres, base64), :gP poll, :gQ result.
namespace AidIni {
static bool sent, waiting;
static uint32_t start;
static uint8_t buf[56], used;
static String result="AID,IDLE#";
static void checksum(uint8_t *b,unsigned n,uint8_t &a,uint8_t &c) {
    a=c=0;
    for(unsigned i=2;i<n-2;++i){a+=b[i];c+=a;}
}
static void expire() {
    if(waiting && millis()-start>4000){waiting=false;used=0;result="AID,TIMEOUT#";}
}
static bool consume(uint8_t b) {
    expire();
    if(!waiting) return false;
    static const uint8_t prefix[]={0xb5,0x62,0x0b,0x01,48,0};
    if(used<sizeof(prefix) && b!=prefix[used]){
        used=b==0xb5?1:0;
        if(used) buf[0]=b;
        return used!=0;
    }
    buf[used++]=b;
    if(used==sizeof(buf)){
        used=0;
        uint8_t a,c;
        checksum(buf,sizeof(buf),a,c);
        if(a==buf[54] && c==buf[55]){
            int32_t xyz[3];uint32_t acc,flags;
            memcpy(xyz,buf+6,12);memcpy(&acc,buf+18,4);memcpy(&flags,buf+50,4);
            result=String("AID,OK,")+String(flags)+","+String(xyz[0])+","+String(xyz[1])+","+String(xyz[2])+","+String(acc)+"#";
            waiting=false;
        }
    }
    return true;
}
}
String gpsAidCommand(char op,const uint8_t *xyz) {
    using namespace AidIni;
    expire();checkVersionTimeout();
    if(op=='Q') return result;
    if(waiting || verPoll.active) return "AID,BUSY#";
    uint8_t msg[56]={0xb5,0x62,0x0b,0x01};
    if(op=='A' && xyz){
        if(sent) return "AID,ALREADY#";
        if(gps.location.isValid() && gps.location.age()<10000) return "AID,FIX#";
        int32_t v[3];memcpy(v,xyz,12);
        double r2=0;
        for(auto k:v) r2+=double(k)*k;
        if(r2<6.34e8*6.34e8 || r2>6.40e8*6.40e8) return "AID,RANGE#";
        msg[4]=48;
        memcpy(msg+6,xyz,12);
        uint32_t accuracy=10000; // 100 m, includes unknown height
        memcpy(msg+18,&accuracy,4);
        msg[50]=1; // only position valid
        checksum(msg,56,msg[54],msg[55]);
        sent=true;
        return GPS_SERIAL_PORT.write(msg,56)==56 ? "AID,SENT#" : "AID,WRITE_ERROR#";
    }
    if(op!='P') return "AID,ERROR#";
    checksum(msg,8,msg[6],msg[7]);
    if(GPS_SERIAL_PORT.write(msg,8)!=8) return "AID,WRITE_ERROR#";
    start=millis();used=0;waiting=true;
    result="AID,WAIT#";
    return result;
}

#endif

static TinyGPSCustom gpsViewBD(gps, "BDGSV", 3);
static TinyGPSCustom gpsViewGB(gps, "GBGSV", 3);
static bool activeRmc;

static int visibleCount(TinyGPSCustom &view) {
    if (!view.isValid() || view.age() > 10000UL) return -1;
    const char *v=view.value();
    if (!*v) return -1;
    int n=0;
    for (;*v;++v) {
        if (*v<'0' || *v>'9') return -1;
        n=10*n+(*v-'0');
        if (n>255) return -1;
    }
    return n;
}

// One decoder owns the stream. Reading characters never adjusts the mount.
static bool decodeGpsByte(int value)
{
    gpsByteSeen = true;
    lastGpsByteMs = millis();
#if GPS_ATGM336H
    if (Casic::consume(value)) return false;
#else
    if (AidIni::waiting && AidIni::consume(value)) return false;
    if (verPoll.active && versionByte(value))
        return false;
#endif
    if (value == '$')
        ++gpsStarts;
    const uint32_t fixes=gps.sentencesWithFix();
    if (!gps.encode(static_cast<char>(value)))
        return false;
    // TinyGPS++ retains the last good coordinates after a void fix.
    if (gps.date.isUpdated()) {
        activeRmc=gps.sentencesWithFix()!=fixes;
        (void)gps.date.value();
    } else if (gps.time.isUpdated() && gps.sentencesWithFix()==fixes) {
        activeRmc=false;
    }
    (void)gps.time.value();
    gpsSentenceSeen = true;
    lastGpsSentenceMs = lastGpsByteMs;
    return true;
}

#if DISPLAY_TYPE == 0
static void pollGpsInput()
{
    // Bound work per iteration so a noisy UART cannot starve mount.loop().
    for (int n = 0; n < 32 && GPS_SERIAL_PORT.available(); ++n)
    {
        const int value = GPS_SERIAL_PORT.read();
        if (value < 0)
            break;
        decodeGpsByte(value);
    }
}
#endif

static int gpsInView(int32_t &age) {
    // GN reports a combined total. Otherwise add GPS and one BeiDou talker.
    TinyGPSCustom &bd=gpsViewBD.age()<=gpsViewGB.age()?gpsViewBD:gpsViewGB;
    int count=visibleCount(gpsViewGN);
    age=count<0 ? -1 : int32_t(gpsViewGN.age());
    if (count<0) {
        const int gp=visibleCount(gpsViewGP), beidou=visibleCount(bd);
        if (gp>=0) { count=gp; age=gpsViewGP.age(); }
        if (beidou>=0) {
            count=gp>=0 ? gp+beidou : beidou;
            if (int32_t(bd.age())>age) age=bd.age();
        }
    }
    return count;
}

String gpsDiagnostics()
{
    const uint32_t now = millis();
    String out;
    out.reserve(144);
    out = "GPS1,";
    out += String(gps.charsProcessed());
    out += ",";
    out += String(gpsStarts);
    out += ",";
    out += String(gps.passedChecksum());
    out += ",";
    out += String(gps.failedChecksum());
    out += ",";
    out += String(gps.sentencesWithFix());
    out += ",";
    out += gpsByteSeen ? String(now - lastGpsByteMs) : String("-1");
    out += ",";
    out += gpsSentenceSeen ? String(now - lastGpsSentenceMs) : String("-1");
    out += ",";
    out += gps.location.isValid() ? String(gps.location.age()) : String("-1");
    out += ",";
    out += gps.satellites.isValid() ? String(gps.satellites.value()) : String("-1");
    out += ",";
    out += gps.satellites.isValid() ? String(gps.satellites.age()) : String("-1");
    int32_t age;
    const int count=gpsInView(age);
    out += ",";
    out += String(count);
    out += ",";
    out += String(age);
    out += "#";
    return out;
}

static bool applyGpsFix()
{
    // GGA can arrive before the first dated RMC. Never sync with stale UTC.
    if (activeRmc && gps.location.isValid() && gps.location.age()<2000UL &&
        gps.date.isValid() && gps.date.age()<2000UL && gps.time.isValid() && gps.time.age()<2000UL &&
        gps.date.month()>=1 && gps.date.month()<=12 && gps.date.day()>=1 && gps.date.day()<=31 &&
        gps.time.hour()<24 && gps.time.minute()<60 && gps.time.second()<60)
    {
        LOG(DEBUG_INFO, "[GPS]: Sync'd GPS location. Age is %d secs", gps.location.age() / 1000);
        LOG(DEBUG_INFO, "[GPS]: Location: %f  %f", gps.location.lat(), gps.location.lng());
        LOG(DEBUG_INFO, "[GPS]: UTC time is %dh%dm%ds", gps.time.hour(), gps.time.minute(), gps.time.second());
        lcdMenu.printMenu("GPS sync'd....");

        DayTime utcNow = DayTime(gps.time.hour(), gps.time.minute(), gps.time.second());
        utcNow.addHours(mount.getLocalUtcOffset());
        mount.setLocalStartTime(utcNow);
        mount.setLocalStartDate(gps.date.year(), gps.date.month(), gps.date.day());
        mount.setLatitude(gps.location.lat());
        mount.setLongitude(gps.location.lng());

        mount.delay(500);

        return true;
    }
    return false;
}

long lastGPSUpdate = 0;
bool gpsAqcuisitionComplete(int &indicator)
{
    #if DISPLAY_TYPE == 0
    // A short explicit sync request may arrive between one-second NMEA bursts.
    if (gps.location.isUpdated() && gps.location.age() < 2000UL &&
        gps.time.age() < 2000UL && gps.date.age() < 2000UL && applyGpsFix())
        return true;
    #endif
    while (GPS_SERIAL_PORT.available())
    {
        int gpsChar = GPS_SERIAL_PORT.read();

    #if DEBUG_LEVEL & DEBUG_GPS
        if ((gpsBufPos < 254) && (gpsChar > 31))
        {
            gpsBuf[gpsBufPos++] = gpsChar;
        }
    #endif
        if (gpsChar == 36)
        {
            // $ (ASCII 36) marks start of message, so we switch indicator every message
            if (millis() - lastGPSUpdate > 500)
            {
                indicator     = adjustWrap(indicator, 1, 0, 3);
                lastGPSUpdate = millis();
            }
        }
        if (gpsChar >= 0 && decodeGpsByte(gpsChar))
        {
    #if DEBUG_LEVEL & DEBUG_GPS
            gpsBuf[gpsBufPos++] = 0;
            LOG(DEBUG_GPS, "[GPS]: Sentence: [%s]", gpsBuf);
            gpsBufPos = 0;
    #endif

            LOG(DEBUG_GPS,
                "[GPS]: Encoded. %l sats, Location is%svalid, age is %lms",
                gps.satellites.value(),
                (gps.location.isValid() ? " " : " NOT "),
                gps.location.age());
            if (applyGpsFix())
                return true;
        }
    }
    return false;
}

    #if DISPLAY_TYPE > 0

// States that HA menu displays goes through
enum haMenuState_t
{
    SHOWING_HA_SYNC = 1,
    SHOWING_HA_SET,
    ENTER_HA_MANUALLY,
    STARTING_GPS,
};

int indicator         = 0;
haMenuState_t haState = STARTING_GPS;

bool processHAKeys()
{
    lcdButton_t key;
    bool waitForRelease = false;

    if (haState == STARTING_GPS)
    {
        if (gpsAqcuisitionComplete(indicator))
        {
            LOG(DEBUG_INFO, "[HA]: GPS acquired");
            GPS_SERIAL_PORT.end();
            haState = SHOWING_HA_SYNC;
        #if SUPPORT_GUIDED_STARTUP == 1
            if (startupState == StartupWaitForHACompletion)
            {
                LOG(DEBUG_INFO, "[HA]: We were in startup, so confirm HA");
                startupState = StartupHAConfirmed;
                inStartup    = true;
            }
        #endif
        }
    }

    if (lcdButtons.keyChanged(&key))
    {
        waitForRelease = true;
        LOG(DEBUG_INFO, "[HA]: Key %d was pressed in state %d", key, haState);
        if (haState == SHOWING_HA_SYNC)
        {
            if (key == btnSELECT)
            {
                haState = STARTING_GPS;
                beginGpsPort();
            }
            else if ((key == btnUP) || (key == btnDOWN))
            {
                haState = SHOWING_HA_SET;
            }
        }
        else if (haState == SHOWING_HA_SET)
        {
            if (key == btnSELECT)
            {
                haState = ENTER_HA_MANUALLY;
            }
            else if ((key == btnUP) || (key == btnDOWN))
            {
                haState = SHOWING_HA_SYNC;
            }
        }
        else if (haState == ENTER_HA_MANUALLY)
        {
            if (key == btnSELECT)
            {
                DayTime ha(mount.HA());
                EEPROMStore::storeHATime(mount.HA());
                lcdMenu.printMenu("Stored.");
                mount.delay(500);
                haState = SHOWING_HA_SET;
        #if SUPPORT_GUIDED_STARTUP == 1
                if (startupState == StartupWaitForHACompletion)
                {
                    startupState = StartupHAConfirmed;
                    inStartup    = true;
                }
        #endif
            }
            else if (key == btnUP)
            {
                DayTime ha(mount.HA());
                if (HAselect == 0)
                    ha.addHours(1);
                if (HAselect == 1)
                    ha.addMinutes(1);
                mount.setHA(ha);
            }
            else if (key == btnDOWN)
            {
                DayTime ha(mount.HA());
                if (HAselect == 0)
                    ha.addHours(-1);
                if (HAselect == 1)
                    ha.addMinutes(-1);
                mount.setHA(ha);
            }
            else if (key == btnLEFT)
            {
                HAselect = adjustWrap(HAselect, 1, 0, 1);
            }
        }

        if (key == btnRIGHT)
        {
            LOG(DEBUG_INFO, "[HA]: Right Key was pressed");
            if (haState == STARTING_GPS)
            {
                LOG(DEBUG_INFO, "[HA]: In GPS Start mode, switching to manual");
                GPS_SERIAL_PORT.end();
                haState = SHOWING_HA_SYNC;
            }
        #if SUPPORT_GUIDED_STARTUP == 1
            else if (startupState == StartupWaitForHACompletion)
            {
                LOG(DEBUG_INFO, "[HA]: In Startup, not in GPS Start mode, leaving");
                startupState = StartupHAConfirmed;
                inStartup    = true;
            }
        #endif
            else
            {
                LOG(DEBUG_INFO, "[HA]: leaving HA");
                lcdMenu.setNextActive();
            }
        }
    }

    return waitForRelease;
}

void printHASubmenu()
{
    const char *ind = "*+* ";
    char satBuffer[20];
    if (haState == SHOWING_HA_SYNC)
    {
        sprintf(satBuffer, "%02dh %02dm >Sync", mount.HA().getHours(), mount.HA().getMinutes());
    }
    else if (haState == SHOWING_HA_SET)
    {
        sprintf(satBuffer, "%02dh %02dm >Set", mount.HA().getHours(), mount.HA().getMinutes());
    }
    else if (haState == STARTING_GPS)
    {
        sprintf(satBuffer, "  Found %u sats", static_cast<unsigned>(gps.satellites.value()));
        satBuffer[0] = ind[indicator];
    }
    else if (haState == ENTER_HA_MANUALLY)
    {
        sprintf(satBuffer, " %02dh %02dm", mount.HA().getHours(), mount.HA().getMinutes());
        satBuffer[HAselect * 4] = '>';
    }
    lcdMenu.printMenu(satBuffer);
}

    #endif
#endif
