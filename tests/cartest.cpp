#include <cassert>
#include <cstdint>
#include <cstdio>
using BOOL=int;
constexpr int FALSE=0;
struct Ped{int id=0;bool valid(){return id>0;}bool operator!=(Ped p)const{return p.id!=id;}};
using Vehicle=Ped;
int writes=0,driver=1,model=100;
bool stolenFlag=false,available=true;
bool nativeExists(uint64_t){return available;}
bool doesEntityExist(Vehicle v){return v.valid();}
int getEntityModel(Vehicle){return model;}
Ped playerPedId(){return {1};}
Ped seat(Vehicle,int){return {driver};}
void showNotification(const char*){}
namespace vh{
template<class T> T invoke(uint64_t,Vehicle){return stolenFlag;}
template<class T> void invoke(uint64_t,Vehicle,int v){writes++;stolenFlag=v;}
}
#include "vehicle.h"
int main(){
 CarStatus guard;Vehicle car{5};Ped me{1};
 guard.start(car,me);guard.check();assert(!writes);
 stolenFlag=true;guard.check();guard.end();assert(!stolenFlag&&writes==1);
 stolenFlag=true;guard.start(car,me);guard.end();assert(stolenFlag&&writes==1);
 stolenFlag=false;guard.start(car,me);driver=2;stolenFlag=true;guard.end();assert(writes==1);
 driver=1;stolenFlag=false;guard.start(car,me);model++;stolenFlag=true;guard.end();assert(writes==1);
 available=false;stolenFlag=false;guard.start(car,me);stolenFlag=true;guard.end();assert(writes==1);
 puts("Vehicle flag, preexisting status, driver changes, recycled car and unavailable native OK");
}
