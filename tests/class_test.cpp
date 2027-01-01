#include <cassert>
#include <cstdio>
#include <cstdint>
struct Vehicle{int id;bool valid()const{return id>0;}};
using BOOL=int;
namespace nid{constexpr uint64_t GET_ENTITY_MODEL=42;}
uint64_t missing=0,model=0x9876543212345678ull,kind=0;
bool exists=true,alsoBike=false;
int category=0;
bool nativeExists(uint64_t id){return id!=missing;}
bool doesEntityExist(Vehicle){return exists;}
uint64_t getEntityModel(Vehicle){return model;}
namespace vh {
template<class T>T invoke(uint64_t id,uint64_t key){
 assert(key==0x9876543212345678ull);
 return id==kind||(alsoBike&&id==0xDEDA33888CCE42E0ull);
}
template<class T>T invoke(uint64_t id,Vehicle v){
 assert(id==0xB9A1D69F41F0839Eull&&v.id==1);return category;
}
}
#include "passenger_car.h"
int main(){
 Vehicle v{1};
 using namespace vehicleFilter;
 for(category=-1;category<=30;++category)
    assert(allowed(v)==(category!=8&&category!=14&&category!=15&&category!=16));
 category=20;assert(allowed(v));
 uint64_t blocked[]={bike,boat,jetSki,plane,heli};
 for(auto type:blocked){kind=type;assert(!allowed(v));}
 category=8;alsoBike=true;kind=bicycle;assert(allowed(v));
 kind=quad;assert(allowed(v));alsoBike=false;
 kind=0;missing=nid::GET_ENTITY_MODEL;assert(!allowed(v));
 category=12;assert(allowed(v));
 missing=vehicleClass;kind=jetSki;assert(!allowed(v));
 kind=0;assert(allowed(v));assert(!allowed({0}));
 exists=false;assert(!allowed(v));
 puts("Five exclusions, trucks, vans, pickups, cycles, quads and class fallback OK");
}
