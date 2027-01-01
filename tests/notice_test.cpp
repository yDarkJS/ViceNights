#include <cassert>
#include <cstring>
#include <cstdio>
int n=0;const char* last="";
void box(float x,float y,float w,float h,unsigned){assert(x<.05f&&y<.06f&&w<.25f&&h<.05f);}
void label(const char* s,float x,float y,float){assert(x<.05f&&y<.06f);last=s;++n;}
#include "notice.h"
int main(){
 lang::index=1; Notice a;a.draw(0,false);assert(!n);
 a.show(true,100);a.draw(100,false);assert(n==1&&!strcmp(last,"Acompanhante temporária"));
 a.show(false,200);a.draw(200,true);assert(n==1);
 a.draw(2699,false);assert(n==2&&!strcmp(last,"Acompanhante indisponível"));
 a.draw(2700,false);assert(n==2&&!a.visible);
 for(unsigned i=0;i<3;i++){
   lang::index=i;a.vehicleBlocked(2800);a.draw(2801,false);
   assert(!strcmp(last,lang::vehicleBlocked()));
   a.requestPrivacy(3000);a.draw(3001,false);
   assert(!strcmp(last,lang::privacy()));a.clearPrivacy();assert(!a.visible);
 }
 a.requestPrivacy(3100);a.show(true,3200);a.clearPrivacy();assert(a.visible&&!a.privacy);
 puts("Both notices, position, replacement, menu and expiry OK");
}
