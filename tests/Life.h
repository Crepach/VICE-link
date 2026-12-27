#pragma once
#include "../flipper/life.h"

static Profile fresh(uint32_t now) {
    Profile p=initial_profile(now,1337,NULL);
    seed_stories(&p,now);
    return p;
}

static void set_bond(Profile* p,uint8_t value) {
    for(unsigned h=1;h<=2;h++) {
        p->buddy[h].stat[Love]=value;
        p->buddy[h].stat[Trust]=value;
    }
}

static void test_life(void) {
    const uint32_t t=10*3600u+86400u;
    assert(V2_BYTES==96);
    Profile old=initial_profile(t,55,NULL),p={0};
    old.last_hero=2;
    interact(&old,2,Kiss,0,t);
    interact(&old,2,Care,0,t+10);
    old.pending=8;
    memcpy(&p,&old,V2_BYTES);
    seed_stories(&p,t+12);
    seed_stories(&p,t+13);
    assert(valid_profile(&p) && !memcmp(&p,&old,V2_BYTES));
    Story* s=story(&p,2);
    assert(s->entries==2 && !s->journal[0].at && s->journal[0].kind==OldAction+Care);
    assert(s->journal[1].kind==OldAction+Kiss && !story(&p,1)->entries);
    assert(!update_life(&p,t+26) && update_life(&p,t+27));
    assert(s->unread==Hello && story(&p,1)->unread==Hello);
    update_life(&p,t+86400);
    assert(s->unread==Hello && s->cycle==1 && !s->goal && p.pending==8);
    Story other=*story(&p,1);
    assert(answer_letter(&p,2,Hello,1,true,t+86400));
    assert(!answer_letter(&p,2,Hello,0,true,t+86400));
    assert(!memcmp(&other,story(&p,1),sizeof(other)) && !s->unread && s->received==1);
    assert(s->journal[0].kind==SceneBase+Hello && s->journal[0].option==1 && s->souvenirs[Note]);
    p.stories[0].entries=MemoryCount+1;
    assert(!valid_profile(&p));
    p.stories[0]=other;
    s->journal[0].option=2;
    assert(!valid_profile(&p));
    puts("PASS: v2 save migration, offline mail queue, per-partner journal and stale replies");

    for(unsigned hero=1;hero<=2;hero++) {
        for(unsigned g=GoalChat;g<GoalCount;++g) {
            unsigned id=AskChat+g-1;
            p=fresh(t);
            s=story(&p,hero);
            s->unread=(uint8_t)id;
            assert(answer_letter(&p,hero,id,1,true,t) && !s->goal && !p.pending);
            s->unread=(uint8_t)id;
            assert(answer_letter(&p,hero,id,0,true,t+1) && s->goal==g);
            assert(!make_promise(&p,hero,g,t+2) && s->deadline==t+1+PROMISE_TIME);
            assert(local_action(&p,hero,goal_action(g),0,1,s->deadline-1)==Warm);
            assert(!s->goal && !s->deadline && s->kept==1 && s->souvenirs[SpareKey]);
            assert(s->journal[0].kind==Fulfilled && p.pending==(g==GoalCare?4:3));
            assert(!story(&p,3-hero)->kept && valid_profile(&p));
        }
        p=fresh(t);
        s=story(&p,hero);
        Buddy* b=&p.buddy[hero];
        int trust=b->stat[Trust];
        assert(make_promise(&p,hero,GoalCare,t));
        update_life(&p,t+1800);
        Profile restarted=p;
        p=restarted;
        update_life(&p,t-100);
        assert(s->deadline==t-100+PROMISE_TIME-1800);
        uint32_t due=s->deadline;
        update_life(&p,due);
        assert(!s->goal && s->grudge==1 && s->unread==Hurt && b->stat[Trust]==trust-6);
        assert(p.pending==-4 && s->journal[0].kind==Missed);
        update_life(&p,due+86400);
        assert(p.pending==-4 && b->stat[Trust]==trust-6 && s->journal[0].kind==Missed);
        assert(local_action(&p,hero,Joke,0,1,due+86400)==Refused);
        assert(local_action(&p,hero,Care,0,1,due+86410)==Warm);
        assert(!s->grudge && !s->unread && s->souvenirs[Ribbon]);
        b->topic=(uint8_t)(hero==1?8:9);
        assert(local_action(&p,hero,Chat,2,0,due+86420)==Cool);
        assert(s->grudge==2 && s->unread==Jealous && s->journal[0].variant==(hero==1?8:9));
        assert(answer_letter(&p,hero,Jealous,0,true,due+86421));
        assert(!s->grudge && valid_profile(&p));
    }
    puts("PASS: 3 promises, refusal, fulfilment, clock rewind, single penalty, jealousy, reconciliation");

    p=fresh(t);
    s=story(&p,1);
    const uint8_t thresholds[]={0,20,40,60,80,95};
    for(unsigned i=0;i<6;i++) {
        set_bond(&p,thresholds[i]);
        assert(stage(&p)==i && available(&p,1,LevelFirst+i,false,t));
        assert(!available(&p,1,LevelFirst+i+1,false,t));
        assert(answer_letter(&p,1,LevelFirst+i,1,false,t));
        int sum=p.pending;
        assert(answer_letter(&p,1,LevelFirst+i,0,false,t) && p.pending==sum);
    }
    assert(s->scenes==63 && s->souvenirs[Photo] && s->souvenirs[Locket]);
    assert(!available(&p,1,LateTalk,false,6*3600));
    assert(available(&p,1,LateTalk,false,6*3600-1));
    assert(!available(&p,1,NightRide,false,20*3600-1));
    assert(answer_letter(&p,1,NightRide,1,false,t+10*3600));
    assert(answer_letter(&p,1,LateTalk,0,false,t+10*3600));
    assert(s->nights_done==3 && (s->badges&BIT_AT(NightOwl)));
    assert(make_promise(&p,1,GoalKiss,t+10*3600));
    assert(local_action(&p,1,Night,0,0,t+10*3600)==Refused);
    assert(local_action(&p,1,Kiss,0,0,t+10*3600)==Warm);
    assert(local_action(&p,1,Chat,2,0,t+10*3600+6)==Cool);
    assert(answer_letter(&p,1,Jealous,0,true,t+10*3600+7)==false);
    assert(answer_letter(&p,1,Hurt,0,true,t+10*3600+7));
    for(unsigned a=0;a<ActionCount;++a)
        assert(local_action(&p,1,a,0,1,t+10*3600+12+a*6)<=Bold);
    assert(p.buddy[1].sleep_until && !available(&p,1,LevelFirst,false,t+11*3600));
    assert(!make_promise(&p,1,GoalKiss,t+11*3600));
    assert(favorite(s,1)==Kiss && (s->badges&BIT_AT(AllActions)));
    for(unsigned i=0;i<3;i++) {
        uint32_t day=t+(i+1)*86400u;
        s->unread=0;
        s->invitations=5;
        p.buddy[1].stat[Mood]=100;
        update_life(&p,day);
        assert(s->unread==SeaGlass+i && answer_letter(&p,1,s->unread,0,true,day));
        assert(s->souvenirs[Shell+i]==day);
        s->invitations=5;
        update_life(&p,day+7200);
        assert(s->unread && (s->unread<SeaGlass || s->unread>Lighthouse));
        assert(answer_letter(&p,1,s->unread,1,true,day+7200));
    }
    assert(souvenirs(s)==KeepsakeCount && total_bits(s->badges)==BadgeCount);
    assert(s->entries==MemoryCount && valid_profile(&p) && !story(&p,2)->entries);
    assert(s->journal[0].at==t+3*86400u+7200 && s->journal[0].option==1);
    puts("PASS: 6 tiers, repeat rewards, night limits, sleep, 3 dates, 10 keepsakes and 10 badges");

    p=fresh(t);
    s=story(&p,2);
    update_life(&p,t+15);
    assert(answer_letter(&p,2,Hello,1,true,t+16));
    update_life(&p,s->next);
    assert(s->unread==AskCare && answer_letter(&p,2,AskCare,1,true,s->checked));
    update_life(&p,s->next);
    assert(s->unread==Echo && s->recalled==Note);
    assert(answer_letter(&p,2,Echo,1,true,s->checked));
    update_life(&p,s->checked+86400);
    assert(s->unread==MissYou);
    for(unsigned hero=1;hero<=2;++hero) {
        Profile demo=initial_profile(t,17,NULL);
        seed_stories(&demo,t);
        Story* log=story(&demo,hero);
        assert(chat_topic(&demo,hero,t)==0);
        local_action(&demo,hero,Chat,1,0,t+10);
        assert(chat_topic(&demo,hero,t+20)==BoldChat);
        local_action(&demo,hero,Chat,0,BoldChat,t+20);
        assert(log->journal[0].variant==BoldChat && chat_topic(&demo,hero,t+22)==1);
        assert(chat_topic(&demo,hero,t+86400)==ReturnChat);
        remember(log,t+24,Fulfilled,0,Warm,0);
        assert(chat_topic(&demo,hero,t+24)==KeptChat);
        remember(log,t+25,Missed,0,Cool,0);
        assert(chat_topic(&demo,hero,t+25)==MissedChat && valid_profile(&demo));
    }
    puts("PASS: both roles, remembered choices, absence and promise follow-ups");
    puts("PASS: personal requests, callbacks and return after a day away");
}
