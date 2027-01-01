#include <cassert>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <type_traits>
struct Entity{int id;bool valid()const{return id>0;} bool operator==(Entity e)const{return id==e.id;}};
using Ped=Entity;using Vehicle=Entity;using BOOL=int;
struct Vector3{float x,y,z;};
constexpr uint64_t speedId=1,forwardId=2;
namespace vehicleFilter{constexpr uint64_t vehicleClass=3;}
int cls=7;
bool visible=true,cop=false,traffic=false,back=false,same=false,nearby=true;
float dist=9,health=1000;
uint64_t key=11;
bool nativeExists(uint64_t){return true;}
uint64_t modelKey64(const char* name){return !strcmp(name,"baller")?11:12;}
uint64_t getEntityModel(Entity){return key;}
bool doesEntityExist(Entity q){return q.valid();}
bool isPedHuman(Entity){return true;}
bool isPedDeadOrDying(Entity){return false;}
bool isPedInAnyVehicle(Entity){return same||traffic;}
Entity getVehiclePedIsUsing(Entity){return {same?3:5};}
Vector3 getEntityCoords(Entity e){return {e.id==4?dist:0,0,0};}
template<class F>bool forEachNearbyPed(Ped,F inspect){
 if(!nearby)return false;
 inspect(Ped{1});inspect(Ped{2});inspect(Ped{4});return true;
}
int worldGetAll(int,Entity* a,int){a[0]={4};return 1;}
namespace vh{
template<class T>T invoke(uint64_t id,Entity){
 if constexpr(std::is_same_v<T,Vector3>)return {back?1.f:-1.f,0,0};
 else if(id==3)return cls;
 else if(id==1)return 4;
 else if(id==0xCC532654BF7AE433ull)return cop;
 else return health;
}
template<class T>T invoke(uint64_t,Entity,Entity,int){return visible;}
}
#include "observers.h"
#include "payment.h"
int main(){
 using namespace nightlife;
 Entity car{3};
 for(int c=0;c<30;++c)for(unsigned b=0;b<=100;b+=10){
    cls=c;
    for(int h=0;h<2;++h){
        health=h?300:1000;
        auto r=rating(car);
        assert(r.finalChance(b)==adjusted(car,b));
        assert(r.finalChance(b,false)==b);
    }
 }
 cls=7;health=1000;
 assert(adjusted(car,40)==70);cls=6;assert(adjusted(car,40)==60);
 cls=2;assert(adjusted(car,40)==55);cls=1;assert(adjusted(car,40)==50);
 key=99;assert(adjusted(car,40)==40);cls=20;assert(adjusted(car,40)==25);
 health=300;assert(adjusted(car,40)==0);cls=0;assert(adjusted(car,40)==15);
 assert(adjusted(car,100)==100);cls=7;health=1000;assert(adjusted(car,0)==0&&adjusted(car,90)==100);
 auto check=[&](){return inspect({1},{2},car);};
 assert(check()==Spot::Public);visible=false;assert(check()==Spot::Clear);
 visible=true;back=true;assert(check()==Spot::Clear);
 dist=4;assert(check()==Spot::Public);same=true;assert(check()==Spot::Clear);
 same=false;traffic=true;assert(check()==Spot::Traffic);dist=9;assert(check()==Spot::Clear);
 traffic=false;dist=16;cop=true;assert(check()==Spot::Police);visible=false;assert(check()==Spot::Clear);
 visible=true;dist=19;assert(check()==Spot::Clear);
 nearby=false;dist=2;assert(check()==Spot::Police);
 Scan scan;assert(scan.due(1,false));scan.fresh=true;scan.last=1;
 assert(!scan.due(400,false)&&scan.due(401,false)&&scan.due(10,true));
 Payment gate;assert(!gate.pressed(true,0,false));assert(!gate.pressed(false,4096,true));
 assert(!gate.pressed(true,4096,true));assert(!gate.pressed(true,0,false));
 assert(gate.pressed(true,4096,true));
 puts("Car bonuses, damage, line of sight, occupants, traffic, police and fresh input OK");
}
