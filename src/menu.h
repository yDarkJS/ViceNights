#pragma once
#include "language.h"
struct VNMenu {
    bool open=false,enabled=true,locked=false;
    unsigned chance=40,prev=0,row=0,model=0,duration=0,price=0,sway=0;
    unsigned ms() const {return duration==0?30000:duration==1?45000:60000;}
    int cost() const {return price==0?50:price==1?75:price==2?100:25;}
    float gain() const {return sway==0?1.f:sway==1?.6f:0.f;}
    bool update(unsigned held,bool ok,bool allowed,bool& spawn){
        spawn=false;
        unsigned edge=held&~prev;prev=held;
        if(!ok||!allowed){open=false;locked=false;return false;}
        if(locked){if(!held)locked=false;return true;}
        if(held==0x108 && edge){open=!open;locked=true;return true;}
        if(!open)return false;
        if(edge&0x2000){open=false;locked=true;return true;}
        if(edge&1)row=(row+7)%8;
        else if(edge&2)row=(row+1)%8;
        else if(edge&(4|8|0x1000)){
            bool accept=edge&0x1000;
            auto step=[&](unsigned& n,unsigned max){n=(n+((edge&4)?max-1:1))%max;};
            switch(row){
            case 0:enabled=!enabled;break;
            case 1:step(duration,3);break;
            case 2:step(price,4);break;
            case 3:step(sway,3);break;
            case 4:if(accept){spawn=true;open=false;locked=true;}else step(model,3);break;
            case 5:
                if(edge&4){if(chance>=10)chance-=10;}
                else if(chance<100)chance+=10;
                break;
            case 6:step(lang::index,3);break;
            case 7:if(accept){enabled=true;chance=40;duration=price=sway=model=row=0;}break;
            }
        }
        return true;
    }
};
