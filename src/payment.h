#pragma once
#include "vise036.h"
enum PaymentResult { Paid, Low, Failed };
struct Payment {
    bool armed=false, spent=false, authorized=false;
    bool pressed(bool parked,unsigned buttons,bool edge){
        authorized=false;
        if(!parked || spent || (buttons & ~0x1000u)){armed=false;return false;}
        if(!buttons){armed=true;return false;}
        if(!edge || !armed)return false;
        armed=false;
        authorized=true;return true;
    }
    PaymentResult pay(const vise_host_api_v1* h,int cost=50){
        if((cost!=25 && cost!=50 && cost!=75 && cost!=100)||spent||!authorized||!h||!h->invoke_native)return Failed;
        spent=true;
        vise_native_ctx_v1 call{};
        call.size=sizeof(call);
        call.arg_count=1;call.args[0]=cost;
        if(h->invoke_native(h->ctx,0x56495345424B4442ull,&call)!=VISE_OK || call.return_count!=1)return Failed;
        return call.returns[0]==cost?Paid:call.returns[0]==0?Low:Failed;
    }
};
