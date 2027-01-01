#include <cassert>
#include <type_traits>
#include <cstdint>
#include <cstdio>
struct Ped {int id=0;bool valid()const{return id!=0;}bool operator==(Ped p)const{return id==p.id;}};
using Vehicle=Ped;using Entity=Ped;using BOOL=int;
constexpr int speedId=0;
namespace nid{enum{SET_BLOCKING_OF_NON_TEMPORARY_EVENTS=1,GET_PED_GROUP_INDEX,IS_PED_IN_GROUP,IS_PED_GROUP_MEMBER,DOES_GROUP_EXIST,SET_PED_AS_GROUP_MEMBER,REMOVE_PED_FROM_GROUP};}
int group=0,driverGroup=10,removed=0,model=100,calls=0,missing=-1;
bool block=false,combat=false,deny=false;
bool nativeExists(uint64_t id){return id!=missing;}
bool isEntityAPed(Ped p){return p.valid();}
bool doesEntityExist(Ped p){return p.valid();}
int getEntityModel(Ped){return model;}
int getPlayerIndex(){return 0;}
Entity getPedGroupIndex(Ped p){return {p.id==1?group:p.id==4?23:driverGroup};}
bool doesGroupExist(Entity e){return e.valid();}
bool delayed=false;bool isPedGroupMember(Ped,Entity e){return !delayed&&group==e.id;}
void setPedAsGroupMember(Ped,Entity e){if(!deny||e.id==23)group=e.id;}
void removePedFromGroup(Ped){removed++;group=0;}
void setBlockingOfNonTemporaryEvents(Ped,bool b){block=b;}
void taskEnterVehicle(Ped,Vehicle,int,int,float,int){calls++;}
bool isVehicleSeatFree(Vehicle,int){return true;}
bool inRange(Ped,Vehicle){return true;}
void showNotification(const char*){}
bool isEntityAMissionEntity(Ped){return false;}
bool isPedAPlayer(Ped p){return p.id==2;}
bool isPedDeadOrDying(Ped){return false;}
int headId=0,slotId=0;bool ambient=false,anchor=false;
namespace vh {
template<class T> T invoke(uint64_t, int){return T{driverGroup};}
template<class T> T invoke(uint64_t, Ped,int slot){
 if constexpr(std::is_same_v<T,Ped>)return Ped{slot==slotId?1:anchor&&slot==5?4:0};
 else return ambient||group!=0;
}
template<class T> T invoke(uint64_t, Ped,Entity){return combat;}
template<class T> T invoke(uint64_t id,Ped){if constexpr(std::is_same_v<T,Ped>)return T{headId};
else return id==0x0FCD5772D974C514ull?block:0;}
}
#include "boarding.h"
int main(){
 Boarding b;Ped p{1},me{2},v{3};
 b.begin(p,v,me);assert(block&&group==10&&calls==1);
 group=0;assert(b.companion.restore(me)&&group==10);
 group=55;assert(!b.companion.restore(me)&&group==55);
 group=0;driverGroup=11;assert(!b.companion.restore(me)&&group==0);
 driverGroup=10;group=10;
 combat=true;assert(b.companion.inCombat());combat=false;
 b.check(v,8000);b.check(v,10000);assert(calls==2);
 b.release();b.release();assert(!block&&!group&&removed==1);
 group=23;block=true;b.begin(p,v,me);b.release();assert(group==23&&block&&removed==1);
 group=0;block=false;b.begin(p,v,me);group=55;b.check(v,8000);assert(calls==3);b.release();assert(group==55&&removed==1);
 group=0;missing=nid::REMOVE_PED_FROM_GROUP;b.begin(p,v,me);b.release();assert(!group&&removed==1);
 missing=-1;driverGroup=0;b.begin(p,v,me);b.release();assert(!group&&removed==1);
 driverGroup=10;deny=true;b.begin(p,v,me);b.release();assert(!group&&removed==1);
 assert(calls==3&&!block);
 assert(!b.begin(p,v,me)&&!b.issued&&!block);assert(!b.issue(v)&&calls==3);
 group=10;assert(!b.issue(v)&&calls==3);
 group=0;b.release();
 deny=false;b.begin(p,v,me);model++;b.release();assert(removed==1);
 group=23;headId=1;assert(!b.begin(p,v,me)&&group==23);
 headId=4;delayed=true;
 int peers=0;
 Companion::peers(Ped{4},me,[&](Ped other){assert(other==p);++peers;});
 assert(peers==1);
 assert(Companion::eligible(p,me));
 assert(b.begin(p,v,me)&&group==10);b.release();assert(group==23);delayed=false;
 assert(b.begin(p,v,me)&&group==10);
 b.release();assert(group==23);
 deny=true;assert(!b.begin(p,v,me)&&group==23);deny=false;
 assert(b.begin(p,v,me));headId=5;b.release();assert(group==0);
 group=23;assert(b.begin(p,v,me));group=77;b.release();assert(group==77);
 group=0;ambient=true;headId=0;
 assert(b.begin(p,v,me)&&group==10);b.release();assert(group==0);
 deny=true;int before=calls;assert(!b.begin(p,v,me)&&calls==before);deny=false;
 ambient=false;group=23;headId=4;slotId=6;peers=0;
 Companion::peers(Ped{4},me,[&](Ped other){assert(other==p);++peers;});assert(peers==1);
 headId=0;anchor=true;assert(b.begin(p,v,me)&&group==10);b.release();assert(group==23);
 anchor=false;assert(Companion::status(p,me)==Companion::Status::Unclear);
 headId=2;assert(Companion::status(p,me)==Companion::Status::Protected);
 headId=1;assert(Companion::status(p,me)==Companion::Status::Leader);
 group=10;assert(Companion::status(p,me)==Companion::Status::Own);
 puts("Temporary companion, combat, restore, group change, missing natives, reused handle OK");
}

