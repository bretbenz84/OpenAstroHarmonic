"""Run after pio run -e oaeboardv1. Optional arguments specify the host C++ compiler and flags."""
from pathlib import Path
import os, shutil, subprocess, sys, tempfile
os.chdir(Path(__file__).resolve().parent.parent/'esp32')
tmp=tempfile.TemporaryDirectory()
p=Path(tmp.name)
for name in ['TinyGPS++.cpp','TinyGPS++.h']:
 shutil.copy(Path('.pio/libdeps/oaeboardv1/TinyGPSPlus/src')/name,p/name)
shutil.copy('src/GpsCasic.hpp',p)
s=Path('src/c72_menuHA_GPS.hpp').read_text()
(p/'gps.hpp').write_text(s[s.index('static TinyGPSCustom'):s.index('long lastGPSUpdate')])
(p/'Arduino.h').write_text(r'''#pragma once
#include <stdint.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef uint8_t byte;
static uint32_t tick=100;
static uint32_t millis(){return tick;}
#define radians(x) ((x)*0.017453292519943295)
#define degrees(x) ((x)*57.29577951308232)
#define sq(x) ((x)*(x))
#define TWO_PI 6.283185307179586
struct String {
 char buf[300]={};
 String(const char *s=""){strcpy(buf,s);}
 template<class T> explicit String(T x){snprintf(buf,sizeof(buf),"%lld",(long long)x);}
 void reserve(unsigned){}
 String& operator+=(char c){size_t n=strlen(buf);buf[n]=c;buf[n+1]=0;return *this;}
 String& operator+=(const String& s){strcat(buf,s.buf);return *this;}
 String operator+(const String& s)const{String t=*this; t+=s;return t;}
 bool operator==(const char*s)const{return !strcmp(buf,s);}
};
''')
(p/'test.cpp').write_text(r'''#include <assert.h>
#include "TinyGPS++.cpp"
#define GPS_ATGM336H 1
#define DISPLAY_TYPE 0
#define LOG(...)
TinyGPSPlus gps;
struct Uart {
 uint8_t data[100];size_t n;
 size_t write(const uint8_t *p,size_t size){memcpy(data,p,size);return n=size;}
 int available(){return 0;}
 int read(){return -1;}
} GPS_SERIAL_PORT;
struct DayTime {DayTime(int,int,int){} void addHours(int){}};
struct Mount {
 void printMenu(const char*){}
 int getLocalUtcOffset(){return 0;}
 void setLocalStartTime(DayTime){}
 void setLocalStartDate(int,int,int){}
 void setLatitude(double){}
 void setLongitude(double){}
 void delay(int){}
} mount,lcdMenu;
#include "gps.hpp"
void nmea(const char *line,bool bad=false){
 unsigned x=bad?1:0;decodeGpsByte('$');
 while(*line){x^=*line;decodeGpsByte(*line++);}
 char end[9];snprintf(end,9,"*%02X\r\n",x);
 for(char *c=end;*c;++c)decodeGpsByte(*c);
}
void frame(uint8_t *p,int n){
 uint32_t x=0;
 for(int i=2;i<n-4;++i)x+=uint32_t(p[i])<<(((i-2)%4)*8);
 memcpy(p+n-4,&x,4);
}
int main(){
 assert(gpsReceiverProbe('E')=="ANT,NONE#");
 nmea("GPTXT,01,01,01,ANTENNA OPEN",true);
 assert(gpsReceiverProbe('E')=="ANT,NONE#");
 nmea("GPTXT,01,01,01,ANTENNA OPEN");
 tick+=25;
 assert(gpsReceiverProbe('E')=="ANT,OPEN,25#");
 assert(GPS_SERIAL_PORT.n==0);
 assert(gpsReceiverProbe('H')=="HW,WAIT#");
 uint8_t poll[]={186,206,0,0,10,9,0,0,10,9};
 assert(GPS_SERIAL_PORT.n==10 && !memcmp(GPS_SERIAL_PORT.data,poll,10));
 assert(gpsVersionPoll(true)=="VER,BUSY#");
 nmea("GNTXT,01,01,01,ANTENNA SHORT");
 assert(gpsReceiverProbe('E')=="ANT,SHORT,0#");
 uint8_t h[66]={186,206,56,0,10,9,11};
 h[26]=2;h[18]=22;
 for(auto b:h)decodeGpsByte(b);
 assert(gpsReceiverProbe('S')=="HW,WAIT#");
 frame(h,66);for(auto b:h)decodeGpsByte(b);
 assert(gpsReceiverProbe('S')=="HW,OK,2,11,0,0,22,0,0#");
 assert(gpsReceiverProbe('H')=="HW,WAIT#");
 uint8_t reject[14]={186,206,4,0,5,0,10,9};
 frame(reject,14);for(auto b:reject)decodeGpsByte(b);
 assert(gpsReceiverProbe('S')=="HW,NACK#");
 gpsReceiverProbe('H');tick+=3600;
 assert(gpsReceiverProbe('S')=="HW,TIMEOUT#");
 nmea("GPTXT,01,01,01,ANTENNA OK");
 assert(gpsReceiverProbe('E')=="ANT,OK,0#");
 GPS_SERIAL_PORT.n=0;
 puts("PASS antenna alerts, checksums, MON-HW query, reply, busy, NACK and timeout");
 nmea("GNRMC,090000.00,V,,,,,,,010126,,,N");
 nmea("GPGSV,1,1,04,01,13,030,26");
 nmea("BDGSV,1,1,03,03,20,050,35");
 assert(strstr(gpsDiagnostics().buf,",7,0#") && !applyGpsFix() && GPS_SERIAL_PORT.n==0);
 nmea("GBGSV,1,1,03,03,20,050,35");
 assert(strstr(gpsDiagnostics().buf,",7,0#"));
 nmea("GNGSV,1,1,08,01,13,030,26");
 assert(strstr(gpsDiagnostics().buf,",8,0#"));
 assert(gpsVersionPoll(true)=="VER,WAIT#");
 const char *pcas="$PCAS06,0*1B\r\n";
 assert(GPS_SERIAL_PORT.n==strlen(pcas) && !memcmp(GPS_SERIAL_PORT.data,pcas,strlen(pcas)));
 nmea("GPTXT,01,01,02,SW=URANUS2,V2.2.1.0",true);
 nmea("GPTXT,01,01,02,MO=GB");
 assert(gpsVersionPoll(false)=="VER,WAIT#");
 nmea("GPTXT,01,01,02,SW=URANUS2,V2.2.1.0");
 assert(gpsVersionPoll(false)=="VER,OK,URANUS2 V2.2.1.0,PCAS06#");
 assert(gpsReceiverProbe('M')=="VER,WAIT#");
 nmea("GNTXT,01,01,02,MO=GB");
 assert(gpsVersionPoll(false)=="VER,OK,GB,MODE#");
 assert(gpsReceiverProbe('B')=="VER,WAIT#");
 uint8_t nack[14]={186,206,4,0,5,0,10,4,0,0};
 frame(nack,14);
 for(auto b:nack)decodeGpsByte(b);
 assert(gpsVersionPoll(false)=="VER,NACK#");
 assert(gpsReceiverProbe('I')=="RX,NACK,10,4#");
 assert(gpsReceiverProbe('B')=="VER,WAIT#");
 uint8_t query[]={186,206,0,0,10,4,0,0,10,4};
 assert(GPS_SERIAL_PORT.n==10 && !memcmp(GPS_SERIAL_PORT.data,query,10));
 assert(gpsAidCommand('P',nullptr)=="AID,BUSY#");
 uint8_t v[74]={186,206,64,0,10,4};
 memcpy(v+6,"GNSS",4);memcpy(v+38,"AT6558",6);
 for(auto b:v)decodeGpsByte(b);
 assert(gpsVersionPoll(false)=="VER,WAIT#");
 frame(v,sizeof(v));for(auto b:v)decodeGpsByte(b);
 assert(gpsVersionPoll(false)=="VER,OK,GNSS,AT6558#");
 gpsVersionPoll(true);
 nmea("GPGSV,1,1,02,01,13,030,26");
 assert(gpsViewGP.isValid() && !strcmp(gpsViewGP.value(),"02"));
 tick+=4000;assert(gpsVersionPoll(false)=="VER,TIMEOUT#");
 int32_t xyz[]={637813700,0,0};
 assert(gpsAidCommand('A',(uint8_t*)xyz)=="AID,SENT#");
 assert(gpsAidCommand('A',(uint8_t*)xyz)=="AID,ALREADY#");
 uint8_t a[66]={186,206,56,0,11,1};
 double x=6378137;float var=10000;
 memcpy(a+6,&x,8);memcpy(a+42,&var,4);a[61]=1;frame(a,66);
 assert(GPS_SERIAL_PORT.n==66 && !memcmp(a,GPS_SERIAL_PORT.data,66));
 assert(gpsAidCommand('P',nullptr)=="AID,WAIT#");
 for(auto b:a)decodeGpsByte(b);
 assert(gpsAidCommand('Q',nullptr)=="AID,OK,1,637813700,0,0,10000#");
 const char *ok="GNRMC,090001.00,A,5100.000,N,00100.000,E,0.0,0.0,010126,,,A";
 nmea(ok,true);assert(!applyGpsFix());
 nmea(ok);assert(applyGpsFix());
 nmea("GNGGA,090002.00,,,,,0,00,99.99,,,,,,");assert(!applyGpsFix());
 nmea(ok);nmea("GNRMC,090002.00,V,,,,,,,010126,,,N");assert(!applyGpsFix());
 nmea(ok);tick+=3000;assert(!applyGpsFix());
 puts("PASS NMEA and GSV, CASIC version, corrupt checksum, busy, timeout, assistance, valid/void/stale fixes");
}
''')
exe=p/('gps_test.exe' if os.name=='nt' else 'gps_test')
subprocess.run([*(sys.argv[1:] or ['g++']), '-DARDUINO=10800','-std=c++11','test.cpp','-o',str(exe)],cwd=p,check=True)
subprocess.run([str(exe)],check=True)
tmp.cleanup()
