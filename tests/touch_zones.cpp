#include "../firmware/esp32/src/CivilTime.hpp"
#include <cassert>
#include <cstdio>
#include <cstring>
using namespace Civil;

static uint8_t check(int lat,int lon,int winter,int summer) {
    uint8_t rule=locate(lat,lon);
    assert(rule);
    assert(labels[at(rule,2027,1,10,12,0)].minutes==winter);
    assert(labels[at(rule,2027,7,10,12,0)].minutes==summer);
    return rule;
}

int main() {
    auto pacific=check(3858160,-12149440,-480,-420);
    check(4071280,-7400600,-300,-240);
    check(4187810,-8762980,-360,-300);
    check(3973920,-10499030,-420,-360);
    check(3344840,-11207400,-420,-420); // Phoenix
    check(3579100,-10910900,-420,-360); // Window Rock
    check(6121810,-14990030,-540,-480);
    check(2130690,-15785830,-600,-600);
    auto london=check(5150740,-12780,0,60);
    auto berlin=check(5252000,1340500,60,120);
    check(3872230,-913930,0,60);
    check(4041680,-370380,60,120);
    check(6016990,2493840,120,180);
    check(6414660,-2194260,0,0);
    check(4100820,2897840,180,180);
    check(-3386880,15120930,660,600);
    auto nepal=check(2771740,8532400,345,345);
    assert(!locate(0,-14000000));
    assert(!at(pacific,2051,1,1,0,0));
    assert(!at(pacific,2027,2,29,0,0));
    auto expect=[](uint8_t rule,int month,int day,int hour,int minute,const char *name) {
        assert(!strcmp(labels[at(rule,2027,month,day,hour,minute)].name,name));
    };
    expect(pacific,3,14,9,59,"PST"); expect(pacific,3,14,10,0,"PDT");
    expect(pacific,11,7,8,59,"PDT"); expect(pacific,11,7,9,0,"PST");
    expect(london,3,28,0,59,"GMT"); expect(london,3,28,1,0,"BST");
    expect(berlin,10,31,0,59,"CEST"); expect(berlin,10,31,1,0,"CET");
    TouchLink::Status s={};
    s.year=27; s.month=3; s.day=14; s.hour=2; s.offset=-8;
    display(s,pacific);
    assert(s.hour==3 && s.offset==-8);
    s.year=26; s.month=12; s.day=31; s.hour=20; s.offset=0;
    display(s,nepal);
    assert(s.year==27 && s.month==1 && s.day==1 && s.hour==1 && s.minute==45);
    assert(mountHours(s.zone)==0);
    puts("Civil time tests passed");
}
