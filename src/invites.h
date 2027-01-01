#pragma once
#include <cstdint>
#include "street_rules.h"
namespace invites {
static bool known(uint64_t model){
    static constexpr uint64_t ids[]={
#include "ids.inc"
    };
    unsigned lo=0,hi=sizeof(ids)/sizeof(ids[0]);
    while(lo<hi){
        unsigned m=(lo+hi)/2;
        if(ids[m]==model)return true;
        if(ids[m]<model)lo=m+1;else hi=m;
    }
    return false;
}
static bool accepts(uint64_t a,uint64_t b,uint64_t model,unsigned session,unsigned chance=40){
    uint64_t n=a^(b*0x9E3779B97F4A7C15ull)^model^session;
    n=(n^(n>>30))*0xbf58476d1ce4e5b9ull;
    n=(n^(n>>27))*0x94d049bb133111ebull;
    return ((n^(n>>31))%100)<chance;
}
}
