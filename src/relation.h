#pragma once
#include "language.h"
#include <cmath>
#include <cstdint>
struct Relationship {
    static constexpr uint64_t readId=0x90E741FD01D39097ull,writeId=0xE511D254B392363Dull,
        lockId=0x7FDE211BF54D8DD8ull,gradeId=0x3F29BC097139E9E0ull;
    unsigned started=0;
    int before=0,target=0;
    bool pending=false;
    static int grade(int v){return v<21?0:v<61?1:v<86?2:3;}
    static int read(){
        float x=vh::invoke<float>(readId);
        if(!std::isfinite(x)||x<0 || x>100 || fabsf(x-roundf(x))>.01f)return -1;
        return int(roundf(x));
    }
    void finish(unsigned now){
        if(pending)return;
        if(!nativeExists(readId)||!nativeExists(writeId)){
            showNotification(lang::noBond());return;
        }
        if(nativeExists(lockId)&&vh::invoke<int>(lockId)){
            showNotification(lang::locked());return;
        }
        before=read();
        if(before<=0){
            showNotification(before==0?lang::minimum():lang::noRead());return;
        }
        target=before>5?before-5:0;
        pending=true;started=now;
        vh::invoke<void>(writeId,target,0);
    }
    void poll(unsigned now){
        if(!pending||now-started<350)return;
        pending=false;
        int current=read();
        if(current!=target||now-started>3000){
            showNotification(lang::noDrop());return;
        }
        if(grade(current)!=grade(before)&&nativeExists(gradeId)&&
           !(nativeExists(lockId)&&vh::invoke<int>(lockId)))vh::invoke<void>(gradeId,grade(current));
        char msg[96];sprintf_s(msg,lang::bond(),before,current);
        showNotification(msg);
    }
};
