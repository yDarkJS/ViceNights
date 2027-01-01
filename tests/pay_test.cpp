#include "payment.h"
#include <cassert>
#include <cstdio>
static int calls=0;
static int answer=50;
static vise_status_t VISE_CALL debit(void*,uint64_t id,vise_native_ctx_v1* c){
    ++calls;
    assert(id==0x56495345424B4442ull && c->arg_count==1 && c->args[0]==50);
    c->return_count=1;c->returns[0]=answer;
    return answer==-2?VISE_ERR_INVALID_ARG:VISE_OK;
}
int main(){
    vise_host_api_v1 h{};h.invoke_native=debit;
    int cases[]={50,0,-1,-2,25};
    for(int a:cases){
        Payment p; answer=a; calls=0;
        assert(p.pay(&h)==Failed&&calls==0);
        assert(!p.pressed(true,4096,true));
        assert(!p.pressed(true,0,false));
        assert(!p.pressed(false,4096,true));
        assert(!p.pressed(true,4096,false));
        assert(!p.pressed(true,0,false));
        assert(!p.pressed(true,4097,true));
        assert(!p.pressed(true,0,false));
        assert(p.pressed(true,4096,true));
        assert(p.pay(&h)==(a==50?Paid:a==0?Low:Failed));
        assert(!p.pressed(true,0,false)&&!p.pressed(true,4096,true));
        assert(p.pay(&h)==Failed&&calls==1);
    }
    puts("Manual confirmation and debit checks passed");
}
