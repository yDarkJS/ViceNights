#include <cassert>
#include <cstdint>
#include <cstdio>
using Ped=int;using Vehicle=int;using BOOL=int;
constexpr int TRUE=1;
bool convertible=true;
int state=0;
uint64_t missing=0;
bool nativeExists(uint64_t id){return id!=missing;}
namespace vh{
template<class T>T invoke(uint64_t,Vehicle,int){return convertible;}
template<class T>T invoke(uint64_t,Vehicle){return state;}
}
#include "privacy.h"
#include "animation.h"
struct Demo {
 int started=0,frames=0,stops=0;
 bool success=false;
 bool begin(const vn::Scene& s){
   assert(s.driver==1&&s.passenger==2&&s.car==3&&s.durationMs==30000);
   ++started;return true;
 }
 void update(const vn::Scene&,unsigned ms){assert(ms==500);++frames;}
 void finish(const vn::Scene&,bool done){++stops;success=done;}
};
int main(){
 Privacy p;
 assert(!Privacy::needsRoof(3));
 for(state=1;state<=3;state++)assert(Privacy::needsRoof(3));
 state=2;convertible=false;assert(!Privacy::needsRoof(3));
 convertible=true;missing=Privacy::roof;assert(!Privacy::needsRoof(3));
 missing=Privacy::convertible;assert(Privacy::needsRoof(3));
 assert(p.warnOnce(true)&&!p.warnOnce(true)&&!p.warnOnce(false)&&p.warnOnce(true));
 vn::Scene scene{1,2,3,30000};
 vn::AnimationBridge<> stock;assert(!stock.begin(scene));stock.finish(false);
 vn::AnimationBridge<Demo> custom;
 assert(custom.begin(scene));custom.update(500);custom.finish(true);
 custom.finish(false);custom.update(501);
 assert(custom.adapter.success&&custom.adapter.frames==1&&custom.adapter.stops==1);
 assert(custom.begin(scene));custom.finish(false);
 assert(!custom.adapter.success&&custom.adapter.stops==2);
 puts("Convertible states, warning reset, stock motion and custom adapter lifecycle OK");
}
