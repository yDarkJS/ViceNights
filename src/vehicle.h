#pragma once
#include "language.h"
struct CarStatus {
    static constexpr uint64_t stolen=0x14E9193CDDCCA2CFull,mark=0x200DA36593CD037Eull;
    Vehicle car{};
    Ped driver{};
    uint64_t model=0;
    bool clean=false;
    void start(Vehicle v,Ped me){
        car=v;driver=me;model=getEntityModel(v);
        clean=nativeExists(stolen)&&!vh::invoke<BOOL>(stolen,v);
        if(!clean&&nativeExists(stolen))showNotification(lang::oldFlag());
    }
    void check(){
        if(!clean||!car.valid()||!doesEntityExist(car)||getEntityModel(car)!=model||
           playerPedId()!=driver||seat(car,-1)!=driver){clean=false;return;}
        if(!vh::invoke<BOOL>(stolen,car))return;
        if(nativeExists(mark))vh::invoke<void>(mark,car,FALSE);
        showNotification(vh::invoke<BOOL>(stolen,car)?lang::flag():lang::restored());
    }
    void end(){check();clean=false;}
};
