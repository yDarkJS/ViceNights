#include <cassert>
#include <cstdio>
#include <cstdint>
#include <cmath>
static float score;
static int count,grades;
static bool locked,refused,missing;
static bool nativeExists(uint64_t){return !missing;}
static void showNotification(const char*){}
namespace vh {
template<class T> T invoke(uint64_t id){return (T)(id==0x90E741FD01D39097ull?score:float(locked));}
template<class T> void invoke(uint64_t,int target,int z){assert(!z);count++;if(!refused)score=float(target);}
template<class T> void invoke(uint64_t,int g){assert(g>=0&&g<=3);grades++;}
}
#include "relation.h"
int main(){
 Relationship r;
 for(int i=0;i<=100;i++){
  count=grades=0;score=float(i);r.finish(0);r.poll(349);r.poll(350);r.poll(600);
  assert(count==(i>0)&&score==(i>5?i-5:0));
  assert(grades==(r.grade(i)!=r.grade(int(score))));
 }
 count=grades=0;score=62;locked=true;r.finish(0);locked=false;missing=true;r.finish(0);
 missing=false;score=NAN;r.finish(0);score=101;r.finish(0);assert(!count);
 score=62;refused=true;r.finish(0);r.finish(100);r.poll(400);
 assert(count==1&&!grades&&score==62);
 puts("Relationship 0..100, locks, invalid, refused and duplicate OK");
}
