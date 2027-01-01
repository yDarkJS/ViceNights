#include <cassert>
#include <initializer_list>
#include <cmath>
#include <cstdio>
#include <cstdint>
struct Ped {int id=0;bool valid()const{return id>0;}bool operator==(Ped p)const{return id==p.id;}};
using Entity=Ped;using Vehicle=Ped;using BOOL=int;
struct Vector3{float x,y,z;};
namespace nid{constexpr int GET_CLOCK_HOURS=1;}
bool nativeExists(uint64_t){return false;}
namespace vh{template<class T,class... Args>T invoke(uint64_t,Args...){return T{};}}
bool doesEntityExist(Ped p){return p.valid();}
bool isPedAPlayer(Ped p){return p.id==1;}
bool isPedHuman(Ped){return true;}
bool isPedMale(Ped p){return p.id==3;}
bool isPedDeadOrDying(Ped){return false;}
bool isPedInAnyVehicle(Ped){return false;}
bool isEntityAMissionEntity(Ped p){return p.id==4;}
bool unknown=false;uint64_t getEntityModel(Ped){
 if(unknown)return 0;
 static constexpr uint64_t ids[]={
#include "ids.inc"
 };
 return ids[0];
}
int peer=0;
struct Companion{template<class F>static void peers(Ped,Ped,F f){if(peer)f(Ped{peer});}
enum class Status{Ready,Leader,Protected,Own,Unclear,Missing};
static Status status(Ped p,Ped){return p.id==5?Status::Leader:Status::Ready;}};
Vector3 getEntityCoords(Ped p){return {p.id==2?0.f:p.id==9?12.f:float(p.id),0,0};}
int limit=8;
template<class F>void forEachNearbyPed(Ped,F f){for(int i=limit;i>=3;i--)f(Ped{i});}
int fallback=7;int worldGetAll(int,Ped* a,int){a[0]={fallback};return fallback?1:0;}
#include "selection.h"
int main(){
 Ped me{1},v{2};
 assert(pickPassenger({8},me,v).id==8);
 for(int i:{0,3,4,5,9})assert(pickPassenger({i},me,v).id==6);
 limit=5;assert(pickPassenger({},me,v).id==7);
 fallback=0;peer=6;assert(pickPassenger({5},me,v).id==6);
 peer=0;limit=3;Miss why{};
 assert(!pickPassenger({5},me,v,&why).valid()&&why==Miss::Leader);
 assert(!pickPassenger({4},me,v,&why).valid()&&why==Miss::Protected);
 unknown=true;assert(!pickPassenger({6},me,v,&why).valid()&&why==Miss::Model);
 Search s;assert(s.ready(0)&&s.retry(0)&&!s.ready(179)&&s.ready(180));
 assert(s.retry(180)&&!s.retry(360));
 puts("Crowd focus, nearby fallback, protected groups and distance OK");
}

