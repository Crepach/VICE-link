#include <assert.h>
#include <stdio.h>
#include "../flipper/protocol.h"
#include "Life.h"
#include "../flipper/drive.h"

static void test_drive(void) {
    Trip t={0},demo={0};
    Frame f={0};
    f.mode='L'; f.hero=1; f.engine=95; f.driving=true;
    uint32_t now=UINT32_MAX-2500;
    drive(&t,&f,now,1);
    assert(t.armed);
    for(unsigned i=1;i<=21;i++) {
        now+=250;
        f.speed=(uint16_t)(5*i-2);
        drive(&t,&f,now,2);
    }
    assert(t.book.last==5100 && t.book.best==5100 && (t.book.awards&Sprinter));
    assert(!t.racing && !t.armed && valid_book(&t.book) && t.book.log[0].event==Run100);
    f.speed=85; f.stars=2;
    assert(drive(&t,&f,now+=250,3)==-1 && t.chases==1);
    f.stars=0;
    assert(drive(&t,&f,now+=250,4)==3 && t.book.log[0].event==Escaped);
    for(int i=0;i<120;i++) drive(&t,&f,now+=250,5);
    assert(t.book.awards==7 && t.book.log[0].event==Cruise);
    f.engine=72;
    assert(drive(&t,&f,now+=250,6)==-3 && t.book.log[0].event==EngineHit);
    for(unsigned i=0;i<5;i++) {
        f.speed=0; drive(&t,&f,now+=250,7);
        f.speed=40; drive(&t,&f,now+=250,8);
        assert(t.racing);
        f.speed=105; f.new_context=i==0; f.menu=i==1; f.driving=i!=2;
        if(i==3) f.hero=2;
        drive(&t,&f,now+=(i==4?1000:250),9);
        assert(!t.racing && t.book.last==5100);
        f.menu=false; f.driving=true; f.new_context=false;
    }
    for(unsigned i=0;i<20;i++) {
        f.stars=(uint8_t)(i%2); drive(&t,&f,now+=250,10+i);
    }
    assert(t.book.count==8 && t.book.log[0].when==29 && valid_book(&t.book));
    RoadBook old=t.book;
    f.mode='D'; f.speed=0; drive(&demo,&f,now,11);
    f.speed=50; drive(&demo,&f,now+600,11);
    f.speed=100; drive(&demo,&f,now+1200,11);
    assert(demo.book.last==1200 && !memcmp(&t.book,&old,sizeof(old)));
    t.book.log[0].event=EventCount;
    assert(!valid_book(&t.book));
    puts("PASS: sprint, rollover, context, 3 goals, trip reactions, journal, DEMO isolation");
}

int main(void) {
    Frame f;
    uint8_t data[WIRE_SIZE];
    const char* wait="0401570000000000000000000000000000000038";
    assert(unhex(wait,data) && decode_frame(data,&f) && f.mode=='W');
    char line[WIRE_TEXT+1];
    hex_reply(data,line);
    assert(!strcmp(wait,line) && !unhex("short",data));
    unsigned bits=1u | 75u<<2 | 3u<<9 | 1u<<12 | 90u<<13 | 83u<<23 | 1u<<30;
    unsigned social=76u | 3u<<7 | 2u<<9 | 2u<<11 | 1u<<13 | 2u<<14 | 17u<<16;
    memcpy(data+3,&bits,4); memcpy(data+7,&social,4);
    data[2]='L'; data[19]=checksum(data);
    assert(decode_frame(data,&f) && f.hero==1 && f.hp==75 && f.stars==3 && f.driving);
    assert(f.speed==90 && f.engine==83 && f.bond==76 && f.tier==3 && f.temper==2);
    assert(f.group==2 && f.phone && f.partner==2 && f.metres==17);
    for(int i=0;i<20;i++) {
        data[i]^=1; assert(!decode_frame(data,&f)); data[i]^=1;
    }
    assert(!can_run(&f,Heal));
    for(unsigned code=NoArmour;code<=LostPin;++code) {
        data[18]=(uint8_t)(code<<4); data[19]=checksum(data);
        assert(decode_frame(data,&f) && f.result==code && !f.new_context);
    }
    data[17]=255; data[18]=31; data[19]=checksum(data);
    assert(decode_frame(data,&f) && can_run(&f,Heal) && can_run(&f,Repair) && can_run(&f,Sunrise));
    assert(f.result==Checked && !can_run(&f,13) && !can_run(&f,0));
    data[15]=3; data[16]=0xa8; data[19]=checksum(data);
    assert(decode_frame(data,&f) && can_run(&f,Waypoint) && can_run(&f,FavoriteCar) && !f.amount);
    data[15]=4; data[19]=checksum(data); assert(!decode_frame(data,&f));
    data[15]=data[16]=0;
    data[18]|=128; data[19]=checksum(data);
    assert(decode_frame(data,&f) && f.new_context && f.result==Checked);
    f.driving=false; assert(!can_run(&f,Repair) && !can_run(&f,Refuel));
    f.menu=true; assert(!can_run(&f,Heal));
    data[2]='D'; data[19]=checksum(data); assert(!decode_frame(data,&f));
    data[2]='L'; data[17]=0; data[18]=0;
    data[3]|=3; data[19]=checksum(data); assert(!decode_frame(data,&f));
    data[3]&=~3; data[2]='D'; data[11]=1; data[15]=2; data[19]=checksum(data);
    assert(!decode_frame(data,&f));
    puts("PASS: common USB/BLE codec, invalid data and DEMO isolation");

    Legacy old={{{50,50},{80,61},{45,78}},1,2};
    assert(sizeof(old)==8);
    uint32_t t=10*3600;
    Profile p=initial_profile(t,123,&old);
    assert(valid_profile(&p) && p.mute && p.last_hero==2 && !p.pending);
    assert(p.buddy[1].stat[Mood]==80 && p.buddy[2].stat[Trust]==78 && closeness(&p)==59);
    Buddy other=p.buddy[2];
    assert(interact(&p,1,Flirt,0,t)==Bold && p.pending==1);
    assert(!memcmp(&other,&p.buddy[2],sizeof(other)));
    assert(interact(&p,1,Kiss,0,t+1)==TooSoon && interact(&p,1,Flirt,0,t+6)==Repeated);
    assert(p.pending==1 && interact(&p,1,Night,0,t+12)==Daytime);
    p.buddy[2].stat[Energy]=3;
    assert(interact(&p,2,Joke,0,t+12)==Refused && p.pending==1);
    assert(interact(&p,2,Care,0,t+20)==Warm && p.pending==3);
    assert(acknowledge(&p,123,2) && p.pending==1 && !acknowledge(&p,123,2));
    assert(interact(&p,1,Chat,2,t+30)==Cool && p.pending==-1);
    assert(interact(&p,1,Night,0,21*3600)==Warm);
    assert(interact(&p,1,Dare,0,22*3600)==Resting);
    advance_time(&p,33*3600);
    assert(p.buddy[1].stat[Energy]==100 && !p.buddy[1].sleep_until && !p.gained);
    advance_time(&p,t);
    assert(!p.buddy[1].last && valid_profile(&p));
    for(unsigned i=0;i<500;i++) interact(&p,1,i%7,0,t+i*8);
    assert(p.gained==12 && p.lost<=6 && valid_profile(&p));
    Profile chats=initial_profile(t,55,NULL);
    for(unsigned n=0;n<TOPICS;n++) {
        assert(chats.buddy[1].topic==n);
        interact(&chats,1,Chat,n%2,t+n*6);
        assert(valid_profile(&chats) && chats.buddy[2].topic==0);
    }
    assert(!chats.buddy[1].topic && chats.gained==1);
    p.buddy[1].stat[Mood]=101;
    assert(!valid_profile(&p));
    puts("PASS: v1 migration, independent profiles, choices, RTC, limits, receipt replay");
    test_life();
    test_drive();
}
