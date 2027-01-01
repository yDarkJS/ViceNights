#include "invites.h"
#include <cassert>
#include <cstdio>
int main(){
 const uint64_t models[]={
 #include "ids.inc"
 };
 assert(!invites::known(0));
 for(auto m:models)assert(invites::known(m));
 for(int h=0;h<24;h++)assert(StreetRules::night(h)==(h>=21||h<5));
 unsigned count=0;
 for(unsigned i=1;i<=10000;i++){
    bool a=invites::accepts(i,7,models[0],12345);
    assert(a==invites::accepts(i,7,models[0],12345));
    count+=a;
    bool prev=false;
    for(unsigned pct=0;pct<=100;pct+=10){
      bool yes=invites::accepts(i,7,models[0],12345,pct);
      assert(!prev||yes);if(pct==0)assert(!yes);if(pct==100)assert(yes);prev=yes;
    }
 }
 assert(count>3700&&count<4300);
 printf("Same model, 10000 entities: %u accepted. Stable repeat, 415 models and time gates OK\n",count);
}
