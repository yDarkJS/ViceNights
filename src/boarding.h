#pragma once
#include "companion.h"
struct Boarding {
    Companion companion;
    Ped owner{};
    uint64_t model=0;
    bool issued=false,changed=false,retried=false;
    static constexpr uint64_t getBlock=0x0FCD5772D974C514ull;
    static constexpr uint64_t entering=0xA8DDB87144F9D4D4ull;
    void release(){
        companion.leave();
        if(changed && owner.valid() && doesEntityExist(owner) && getEntityModel(owner)==model)
            setBlockingOfNonTemporaryEvents(owner,false);
        issued=false;changed=false;retried=false;owner=Ped{};
    }
    bool issue(Vehicle v){
        if(issued||!companion.member())return false;
        issued=true;
        taskEnterVehicle(owner,v,20000,0,1.4f,0);
        return true;
    }
    bool begin(Ped p,Vehicle v,Ped driver){
        release();
        owner=p;model=getEntityModel(p);
        if(nativeExists(nid::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS) &&
           (!nativeExists(getBlock)||!vh::invoke<BOOL>(getBlock,p))){
            setBlockingOfNonTemporaryEvents(p,true);changed=true;
        }
        if(!companion.join(p,driver)||!issue(v)){release();return false;}
        return true;
    }
    void check(Vehicle v,unsigned elapsed){
        if(!issued||retried||elapsed<6500||elapsed>=14000||!nativeExists(entering)||
           !owner.valid()||!doesEntityExist(owner)||getEntityModel(owner)!=model||
           vh::invoke<BOOL>(entering,owner)||!isVehicleSeatFree(v,0)||!inRange(owner,v))return;
        if(!companion.member()||vh::invoke<float>(speedId,owner)>.15f)return;
        retried=true;
        taskEnterVehicle(owner,v,int(20000-elapsed),0,1.4f,0);
    }
};
