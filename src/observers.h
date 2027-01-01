#pragma once
#include "nightlife.h"
namespace nightlife {
constexpr uint64_t body=0x81CC3E91BDEEC47Aull,engine=0xBC4DDF7E6F240053ull;
constexpr uint64_t police=0xCC532654BF7AE433ull,los=0xD2DC5E5303200848ull;
inline bool premiumModel(uint64_t id){
    // Editable examples. Use the internal model key, not the display name.
    const char* names[]={"cognoscenti","cognoscenti2","schafter2","schafter5","tailgater",
        "tailgater2","superd","deity","cinquemila","oracle","baller","baller2","baller3",
        "baller4","baller7","baller8","cavalcade","cavalcade2","cavalcade3","jubilee",
        "rebla","toros","xls","xls2","granger2","astron","iwagen","huntley"};
    for(auto name:names)if(modelKey64(name)==id)return true;
    return false;
}
inline Rating rating(Vehicle v){
    int cls=nativeExists(vehicleFilter::vehicleClass)?vh::invoke<int>(vehicleFilter::vehicleClass,v):-1;
    bool premium=(cls==1||cls==2)&&premiumModel(getEntityModel(v));
    bool damaged=(nativeExists(body)&&vh::invoke<float>(body,v)<500.f)||
                 (nativeExists(engine)&&vh::invoke<float>(engine,v)<400.f);
    return {cls,premium,damaged};
}
inline unsigned adjusted(Vehicle v,unsigned base){
    return rating(v).finalChance(base);
}
inline Spot inspect(Ped me,Ped passenger,Vehicle v){
    Spot result=Spot::Clear;
    const auto center=getEntityCoords(v);
    auto examine=[&](Ped q){
        if(result==Spot::Police||q==me||q==passenger||!q.valid()||!doesEntityExist(q))return;
        auto pt=getEntityCoords(q);
        float x=center.x-pt.x,y=center.y-pt.y,z=center.z-pt.z,d2=x*x+y*y+z*z;
        if(!(d2<=324.f)||fabsf(z)>3.5f||!isPedHuman(q)||isPedDeadOrDying(q))return;
        bool cop=nativeExists(police)&&vh::invoke<BOOL>(police,q);
        if(!cop&&d2>144.f)return;
        bool moving=false;
        if(isPedInAnyVehicle(q)){
            auto other=getVehiclePedIsUsing(q);
            if(other==v)return;
            moving=other.valid()&&doesEntityExist(other)&&vh::invoke<float>(speedId,other)>.75f;
        }
        bool facing=false;
        if(!cop&&!moving&&d2>25.f&&nativeExists(forwardId)){
            auto f=vh::invoke<Vector3>(forwardId,q);
            float dot=x*f.x+y*f.y;
            facing=dot>0&&dot*dot>=.5f*(x*x+y*y);
        }
        Spot risk=observer(d2,z,cop,moving,facing,true);
        if(risk==Spot::Clear)return;
        if(nativeExists(los)&&!vh::invoke<BOOL>(los,q,v,17))return;
        if(risk==Spot::Police||result==Spot::Clear)result=risk;
    };
    if(!forEachNearbyPed(me,examine)){
        static Entity nearby[512];
        int count=worldGetAll(0,nearby,512);
        for(int i=0;i<count&&i<512&&result!=Spot::Police;++i)examine(nearby[i]);
    }
    return result;
}
}
