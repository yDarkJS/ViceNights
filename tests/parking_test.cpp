#include <cassert>
#include <cstdint>
#include <cstdio>
using BOOL=int;
constexpr int TRUE=1,FALSE=0;
struct Ped{int id=0;bool valid()const{return id>0;}bool operator==(Ped p)const{return id==p.id;}};
using Vehicle=Ped;
bool on=true,parked=false,available=true;
int model=5,driver=1,gas=0,reverse=0,writes=0;
bool nativeExists(uint64_t id){return available||id==0xF863094301664992ull;}
bool doesEntityExist(Ped p){return p.valid();}
int getEntityModel(Ped){return model;}
Ped playerPedId(){return {1};}
Ped seat(Ped,int){return {driver};}
namespace vh{
template<class T>T invoke(uint64_t id,Vehicle){return id==0xD33613CFE552CF8Aull?on:parked;}
template<class T>void invoke(uint64_t,Vehicle,int v){parked=v;writes++;}
template<class T>void invoke(uint64_t,Vehicle,int v,int instant,int sticky){
 assert(instant&&!sticky);on=v;writes++;
}
template<class T>void invoke(uint64_t,int pad,unsigned key,int){
 assert(!pad);if(key==0x5B9FD4E2u)gas++;else if(key==0x6E1F639Bu)reverse++;else assert(false);
}
}
#include "parking.h"
int main(){
 SceneParking p;
 p.hold();assert(!gas&&!reverse&&on&&!parked);
 p.begin({2},{1});assert(!on&&parked&&gas==1&&reverse==1);
 on=true;parked=false;
 for(int i=0;i<1799;i++)p.hold();
 assert(!on&&parked&&gas==1800&&reverse==1800);
 p.end();p.end();p.hold();assert(on&&!parked&&gas==1800);
 on=false;parked=true;p.begin({2},{1});p.end();assert(!on&&parked);
 on=true;parked=false;p.begin({2},{1});driver=3;p.end();assert(!on&&!parked);
 driver=1;on=true;p.begin({2},{1});model++;int n=writes;p.end();assert(writes==n);
 available=false;int prior=gas;p.begin({2},{1});p.end();assert(gas==prior+1&&writes==n);
 puts("Parking, engine restart, reverse, cancel, missing natives and car changes OK");
}
