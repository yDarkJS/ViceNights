#pragma once
#include "language.h"
struct VNMenu {
    bool config=false;
    unsigned rows()const{return config?4:7;}
    bool influence=true,smart=true;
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
        if(held==0x108 && edge){open=!open;config=false;row=0;locked=true;return true;}
        if(!open)return false;
        if(edge&0x2000){
            if(config){config=false;row=6;}else open=false;
            locked=true;return true;
        }
        if(edge&1)row=(row+rows()-1)%rows();
        else if(edge&2)row=(row+1)%rows();
        else if(edge&(4|8|0x1000)){
            bool accept=edge&0x1000;
            auto step=[&](unsigned& n,unsigned max){n=(n+((edge&4)?max-1:1))%max;};
            if(!config)switch(row){
            case 0:enabled=!enabled;break;
            case 1:step(duration,3);break;
            case 2:step(price,4);break;
            case 3:influence=!influence;break;
            case 4:smart=!smart;break;
            case 5:step(sway,3);break;
            case 6:if(accept||edge&8){config=true;row=0;locked=true;}break;
            }
            else switch(row){
            case 0:if(accept){spawn=true;open=false;locked=true;}else step(model,3);break;
            case 1:
                if(edge&4){if(chance>=10)chance-=10;}
                else if(chance<100)chance+=10;
                break;
            case 2:step(lang::index,3);break;
            case 3:if(accept){enabled=influence=smart=true;chance=40;duration=price=sway=model=0;}break;
            }
        }
        return true;
    }
};
