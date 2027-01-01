#include "controls.h"
#include <cassert>
#include <cstdio>
int main(){
 Controls c;
 c.tick(1,true);assert(!c.call);
 c.tick(0,true);c.tick(1,true);assert(c.call&&!c.confirm);
 for(int i=0;i<300;i++){c.tick(1,true);assert(!c.confirm&&!c.call);}
 c.tick(0x1001,true);assert(c.greet&&!c.call&&!c.confirm);
 c.tick(0x1000,true);assert(!c.confirm);
 c.tick(0,true);c.tick(0x1000,true);assert(c.confirm&&!c.call);
 c.tick(0x1000,true);assert(!c.confirm);
 c.tick(0x2000,true);assert(c.cancel);
 c.tick(0,false);assert(c.cancel);
 c.tick(1,true);assert(!c.call);
 c.tick(0,true);c.tick(0x1001,true);assert(c.greet&&c.call&&!c.confirm);
 c.tick(0,true);c.tick(1,true);assert(c.call);
 c.tick(0,true);c.tick(0x1000,true);assert(c.greet);
 c.tick(0x1000,true);assert(!c.greet);
 c.tick(0x4000,true);assert(c.mock&&!c.greet);
 c.tick(0x2000,true);assert(c.cancel&&!c.greet);
 puts("Up, hold, reconnect, X and cancel OK");
}
