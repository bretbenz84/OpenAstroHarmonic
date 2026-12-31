#pragma once
// ATGM336H-5N CASIC protocol sections 2.13.1 and 2.14.1.
// NMEA remains the sole source of mount location/time. No writes on boot.
namespace Casic {
static_assert(sizeof(double)==8 && sizeof(float)==4, "CASIC needs binary64 and binary32");
enum Request { Idle, Version, Aid, Hardware };
static Request pending;
static uint32_t started;
static uint8_t packet[138], used;
static char textReply[128];
static unsigned textUsed;
static char textQuery;
static String detail="RX,IDLE#";
static bool seeded;
static String hardware="HW,IDLE#";
static const char *antennaEvent=nullptr;
static uint32_t antennaAt;
static const char *antennaName(uint8_t status) {
    switch(status) {
        case 0: return "INIT";
        case 2: return "OK";
        case 3: return "SHORT";
        case 4: return "OPEN";
        default: return "UNKNOWN";
    }
}
static String ver="VER,IDLE#", aid="AID,IDLE#";

// ESP32 uses little-endian values. Avoid unaligned loads from the packed wire format.
template<class T> static T readField(const uint8_t *p) {
    T x;
    memcpy(&x,p,sizeof(x));
    return x;
}
static uint32_t sum(const uint8_t *p, unsigned length) {
    uint32_t total=0;
    for(unsigned i=2;i<6+length;i+=4) total+=readField<uint32_t>(p+i);
    return total;
}
static bool send(uint8_t *p, uint8_t length, uint8_t cls, uint8_t id) {
    p[0]=0xBA; p[1]=0xCE; p[2]=length; p[3]=0; p[4]=cls; p[5]=id;
    uint32_t check=sum(p,length);
    memcpy(p+6+length,&check,4);
    return GPS_SERIAL_PORT.write(p,length+10u)==length+10u;
}
static void expire() {
    if(pending!=Idle && uint32_t(millis()-started)>=3500u) {
        if(pending==Version) ver="VER,TIMEOUT#";
        else if(pending==Hardware) hardware="HW,TIMEOUT#";
        else aid="AID,TIMEOUT#";
        pending=Idle;
        used=0;
    }
}
static String label(const uint8_t *p) {
    String out;
    for(int i=0;i<32 && p[i];++i)
        out+=char(p[i]>=32 && p[i]<=126 && p[i]!=',' && p[i]!='#' ? p[i] : '_');
    return out;
}
static String position(const uint8_t *p) {
    const uint8_t flags=p[55];
    if(!(flags&1)) return "AID,NO_POSITION#";
    if(flags&32) return "AID,LLA#"; // Do not interpret angular coordinates as ECEF.
    String out=String("AID,OK,")+String(unsigned(flags));
    for(int i=0;i<3;++i) {
        double m=readField<double>(p+8*i);
        if(!isfinite(m) || fabs(m)>7e6) return "AID,RANGE#";
        out+=","; out+=String(lround(m*100));
    }
    float variance=readField<float>(p+36);
    if(!isfinite(variance) || variance<0 || variance>1e14f) return "AID,RANGE#";
    return out+","+String(lround(sqrt(variance)*100))+"#";
}
// PCAS06 read-only product queries. Accept only matching, checksummed TXT
// fields during a request. Pass every text byte to the regular NMEA parser.
static void asciiByte(uint8_t b) {
    if(b=='$') textUsed=0;
    if(b=='\r' || b=='\n') {
        const unsigned n=textUsed;
        textUsed=0;
        if(n<14 || textReply[0]!='$' || strncmp(textReply+3,"TXT,",4)) return;
        textReply[n]=0;
        char *end=textReply+n-3;
        if(*end!='*' || !isxdigit(end[1]) || !isxdigit(end[2])) return;
        uint8_t check=0;
        for(char *p=textReply+1;p<end;++p) check^=*p;
        if(check!=strtoul(end+1,nullptr,16)) { detail="RX,BAD_TXT_CHECKSUM#"; return; }
        *end=0;
        char *field=textReply;
        for(unsigned i=0;i<4;++i) {
            field=strchr(field,',');
            if(!field) return;
            ++field;
        }
        if(!*field) return;
        // Unsolicited TXT reports are events, not answers to MON-HW.
        if(!strncmp(field,"ANTENNA ",8)) {
            for(uint8_t i=2;i<=4;i++) if(!strcmp(field+8,antennaName(i))) {
                antennaEvent=antennaName(i);
                antennaAt=millis();
                break;
            }
            return;
        }
        if(pending!=Version || !textQuery) return;
        detail="RX,TXT#";
        bool sw=!strncmp(field,"SW=",3);
        bool mode=!strncmp(field,"MO=",3);
        if(!((textQuery=='0' && sw) || (textQuery=='2' && mode)) || !field[3]) return;
        for(char *p=field+3;*p;++p) if(*p=='#' || *p==',') *p=' ';
        ver=String("VER,OK,")+(field+3)+(sw?",PCAS06#":",MODE#");
        detail=sw?"RX,SW#":"RX,MO#";
        pending=Idle;
        return;
    }
    if(textUsed<sizeof(textReply)-1 && b>=32 && b<=126)
        textReply[textUsed++]=char(b);
    else textUsed=0;
}
static bool consume(uint8_t b) {
    if(pending!=Idle) expire();
    if(pending==Idle) { asciiByte(b); return false; }
    if(!used && b!=0xBA) {
        asciiByte(b);
        return false;
    }
    if(used==1 && b!=0xCE) {
        used=b==0xBA?1:0;
        return used!=0;
    }
    packet[used++]=b;
    if(used<4) return true;
    unsigned len=readField<uint16_t>(packet+2);
    if(len>sizeof(packet)-10 || len%4) {
        detail="RX,BAD_LENGTH#";
        used=0;
        return true;
    }
    if(used!=len+10) return true;
    used=0;
    if(readField<uint32_t>(packet+6+len)!=sum(packet,len)) {
        detail="RX,BAD_BINARY_CHECKSUM#";
        return true;
    }
    const uint8_t cls=packet[4],id=packet[5];
    detail=String("RX,CASIC,")+String(unsigned(cls))+","+String(unsigned(id))+","+String(len)+"#";
    if(cls==5 && id<=1 && len==4) {
        detail=String(id?"RX,ACK,":"RX,NACK,")+String(unsigned(packet[6]))+","+String(unsigned(packet[7]))+"#";
        if(!id && pending==Hardware && packet[6]==10 && packet[7]==9) {
            hardware="HW,NACK#"; pending=Idle;
        } else if(!id && pending==Version && !textQuery && packet[6]==10 && packet[7]==4) {
            ver="VER,NACK#"; pending=Idle;
        } else if(!id && pending==Aid && packet[6]==11 && packet[7]==1) {
            aid="AID,NACK#"; pending=Idle;
        }
    } else if(pending==Hardware && cls==10 && id==9) {
        // CASIC 2.14.2 MON-HW. All offsets are relative to the payload.
        if(len!=56) hardware="HW,LENGTH#";
        else {
            const uint8_t *p=packet+6;
            hardware=String("HW,")+antennaName(p[20])+","+String(unsigned(p[20]));
            for(int i=0;i<3;i++) hardware+=String(",")+String(readField<uint32_t>(p+4*i));
            for(int i=0;i<3;i++) hardware+=String(",")+String(unsigned(readField<uint16_t>(p+12+2*i)));
            hardware+="#";
        }
        pending=Idle;
    } else if(pending==Version && !textQuery && cls==10 && id==4 && len==64) {
        ver=String("VER,OK,")+label(packet+6)+","+label(packet+38)+"#";
        pending=Idle;
    } else if(pending==Aid && cls==11 && id==1 && len==56) {
        aid=position(packet+6);
        pending=Idle;
    }
    return true;
}
static String antennaProbe(char op) {
    expire();
    if(op=='E') {
        if(!antennaEvent) return "ANT,NONE#";
        return String("ANT,")+antennaEvent+","+String(uint32_t(millis()-antennaAt))+"#";
    }
    if(op=='S' || pending==Hardware) return hardware;
    if(pending!=Idle) return "HW,BUSY#";
    uint8_t msg[10]={};
    if(!send(msg,0,10,9)) return hardware="HW,WRITE_ERROR#";
    pending=Hardware; started=millis(); used=0;
    return hardware="HW,WAIT#";
}
static String pollVersion(bool start,char query='0') {
    expire();
    if(!start || pending==Version) return ver;
    if(pending!=Idle) return "VER,BUSY#";
    detail="RX,NONE#";
    textQuery=query;
    textUsed=0;
    if(query) {
        const char *cmd=query=='2'?"$PCAS06,2*19\r\n":"$PCAS06,0*1B\r\n";
        if(GPS_SERIAL_PORT.write(reinterpret_cast<const uint8_t*>(cmd),strlen(cmd))!=strlen(cmd))
            return ver="VER,WRITE_ERROR#";
    } else {
        uint8_t msg[10]={};
        if(!send(msg,0,10,4)) return ver="VER,WRITE_ERROR#";
    }
    pending=Version; started=millis(); used=0;
    return ver="VER,WAIT#";
}
static String assistance(char op,const uint8_t *xyz) {
    expire();
    if(op=='Q') return aid;
    if(pending!=Idle) return "AID,BUSY#";
    uint8_t msg[66]={};
    if(op=='P') {
        detail="RX,NONE#";
        if(!send(msg,0,11,1)) return aid="AID,WRITE_ERROR#";
        pending=Aid; started=millis(); used=0;
        return aid="AID,WAIT#";
    }
    if(op!='A' || !xyz) return "AID,ERROR#";
    if(seeded) return "AID,ALREADY#";
    if(gps.location.isValid() && gps.location.age()<10000) return "AID,FIX#";
    double r2=0;
    for(int i=0;i<3;++i) {
        double m=readField<int32_t>(xyz+4*i)/100.0;
        r2+=m*m;
        memcpy(msg+6+8*i,&m,8);
    }
    if(r2<6.34e6*6.34e6 || r2>6.40e6*6.40e6) return "AID,RANGE#";
    const float variance=10000.0f; // 100 m standard deviation
    memcpy(msg+6+36,&variance,4);
    msg[6+55]=1; // ECEF position only. No time, frequency or persistent settings.
    if(!send(msg,56,11,1)) return aid="AID,WRITE_ERROR#";
    seeded=true;
    return aid="AID,SENT#"; // Transport only. Poll separately for receiver state.
}
}
String gpsReceiverProbe(char op) {
    if(op=='H' || op=='S' || op=='E') return Casic::antennaProbe(op);
    if(op=='I') return Casic::detail;
    return Casic::pollVersion(true,op=='M'?'2':0);
}
String gpsVersionPoll(bool start) { return Casic::pollVersion(start); }
String gpsAidCommand(char op,const uint8_t *xyz) { return Casic::assistance(op,xyz); }
