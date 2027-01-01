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
uint64_t getEntityModel(Ped){
 static constexpr uint64_t ids[]={
#include "ids.inc"
 };
 return ids[0];
}
struct Companion{static bool eligible(Ped p,Ped){return p.id!=5;}};
Vector3 getEntityCoords(Ped p){return {p.id==2?0.f:p.id==9?12.f:float(p.id),0,0};}
int limit=8;
template<class F>void forEachNearbyPed(Ped,F f){for(int i=limit;i>=3;i--)f(Ped{i});}
int worldGetAll(int,Ped* a,int){a[0]={7};return 1;}
#include "selection.h"
int main(){
 Ped me{1},v{2};
 assert(pickPassenger({8},me,v).id==8);
 for(int i:{0,3,4,5,9})assert(pickPassenger({i},me,v).id==6);
 limit=5;assert(pickPassenger({},me,v).id==7);
 puts("Crowd focus, nearby fallback, protected groups and distance OK");
}

