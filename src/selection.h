#include "invites.h"
static Ped generated{};
static bool isNight(){
    return nativeExists(nid::GET_CLOCK_HOURS)&&StreetRules::night(vh::invoke<int>(nid::GET_CLOCK_HOURS));
}
enum class Miss { None, Busy, Protected, Model, Group, Leader, ProtectedGroup, OwnGroup, Missing, Eligible };
static Miss checkPed(Ped p){
    if(!p.valid()||!doesEntityExist(p)||isPedAPlayer(p)||!isPedHuman(p)||isPedMale(p)||
        isPedDeadOrDying(p)||isPedInAnyVehicle(p))return Miss::None;
    if(isEntityAMissionEntity(p)&&p!=generated)return Miss::Protected;
    constexpr uint64_t fleeing=0xC7E07B7D44331FF4ull,combat=0x9959D871B7A60E03ull;
    if(nativeExists(fleeing)&&vh::invoke<BOOL>(fleeing,p))return Miss::Busy;
    if(nativeExists(combat)&&vh::invoke<BOOL>(combat,p,Entity{}))return Miss::Busy;
    return invites::known(getEntityModel(p))?Miss::Eligible:Miss::Model;
}
static bool candidate(Ped p){return checkPed(p)==Miss::Eligible;}
struct Search {
    unsigned tries=0,last=0;
    Miss reason=Miss::None;
    bool ready(unsigned now)const{return !tries||now-last>=180;}
    bool retry(unsigned now){last=now;return ++tries<3;}
};
static Ped pickPassenger(Ped focus,Ped me,Vehicle v,Miss* failure=nullptr){
    if(failure)*failure=Miss::None;
    const Vector3 o=getEntityCoords(v);
    float best=101.f,nearestMiss=101.f;Ped found{};
    auto inspect=[&](Ped p){
        if(p==me||!p.valid()||!doesEntityExist(p))return;
        Vector3 a=getEntityCoords(p);
        float x=a.x-o.x,y=a.y-o.y,z=a.z-o.z,d=x*x+y*y+z*z;
        if(!(d<=100.f&&d<best&&fabsf(z)<2.5f))return;
        Miss why=checkPed(p);
        if(why==Miss::None)return;
        if(why==Miss::Eligible){
            using S=Companion::Status;
            switch(Companion::status(p,me)){
            case S::Ready:best=d;found=p;return;
            case S::Leader:why=Miss::Leader;break;
            case S::Protected:why=Miss::ProtectedGroup;break;
            case S::Own:why=Miss::OwnGroup;break;
            case S::Missing:why=Miss::Missing;break;
            default:why=Miss::Group;break;
            }
        }
        if(failure&&d<nearestMiss){*failure=why;nearestMiss=d;}
    };
    inspect(focus);
    if(found.valid())return found;
    if(focus.valid()&&doesEntityExist(focus)&&isPedHuman(focus))
        Companion::peers(focus,me,inspect);
    forEachNearbyPed(me,inspect);
    if(!found.valid()){
        static Entity actors[1024];
        int count=worldGetAll(0,actors,1024);
        for(int i=0;i<count&&i<1024;++i)inspect(actors[i]);
    }
    return found;
}
