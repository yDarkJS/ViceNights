#pragma once
#include "language.h"
struct Notice {
    bool visible=false,joined=false;
    unsigned started=0;
    bool privacy=false,vehicleWarning=false;
    void vehicleBlocked(unsigned now){show(false,now);vehicleWarning=true;}
    void requestPrivacy(unsigned now){show(false,now);privacy=true;}
    void clearPrivacy(){if(privacy){visible=false;privacy=false;}}
    void show(bool ok,unsigned now){privacy=false;vehicleWarning=false;visible=true;joined=ok;started=now;}
    void draw(unsigned now,bool menuOpen){
        if(!visible)return;
        if(now-started>=2500u){visible=false;return;}
        if(menuOpen)return;
        constexpr float x=.030f,y=.040f;
        box(x,y,privacy?.245f:.165f,.038f,0x100916ed);
        box(x,y,.0022f,.038f,joined?0x44e5bfff:0xff318aff);
        label(vehicleWarning?lang::vehicleBlocked():privacy?lang::privacy():joined?lang::joined():lang::unavailable(),x+.010f,y+.009f,.017f);
    }
};
