#include "invites.h"
static Ped generated{};
static bool isNight(){
    return nativeExists(nid::GET_CLOCK_HOURS)&&StreetRules::night(vh::invoke<int>(nid::GET_CLOCK_HOURS));
}
static bool candidate(Ped p){
    if(!p.valid()||!doesEntityExist(p)||isPedAPlayer(p)||!isPedHuman(p)||isPedMale(p)||
        isPedDeadOrDying(p)||isPedInAnyVehicle(p))return false;
    if(isEntityAMissionEntity(p)&&p!=generated)return false;
    constexpr uint64_t fleeing=0xC7E07B7D44331FF4ull,combat=0x9959D871B7A60E03ull;
    if(nativeExists(fleeing)&&vh::invoke<BOOL>(fleeing,p))return false;
    if(nativeExists(combat)&&vh::invoke<BOOL>(combat,p,Entity{}))return false;
    return invites::known(getEntityModel(p));
}
static Ped pickPassenger(Ped focus,Ped me,Vehicle v){
    const Vector3 o=getEntityCoords(v);
    float best=101.f;Ped found{};
    auto inspect=[&](Ped p){
        if(p==me||!p.valid()||!doesEntityExist(p))return;
        Vector3 a=getEntityCoords(p);
        float x=a.x-o.x,y=a.y-o.y,z=a.z-o.z,d=x*x+y*y+z*z;
        if(d<=100.f&&d<best&&fabsf(z)<2.5f&&candidate(p)&&Companion::eligible(p,me)){best=d;found=p;}
    };
    inspect(focus);
    if(found.valid())return found;
    forEachNearbyPed(me,inspect);
    if(!found.valid()){
        static Entity actors[1024];
        int count=worldGetAll(0,actors,1024);
        for(int i=0;i<count&&i<1024;++i)inspect(actors[i]);
    }
    return found;
}
