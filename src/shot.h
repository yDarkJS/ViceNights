#pragma once
#include "language.h"
#include "motion.h"
struct ShotGuard {
    unsigned since=0;
    bool pending=false;
    const char* check(unsigned elapsed, bool valid, bool cancel, bool connected,
                      bool driver, bool passenger, bool camera, const ShotPose& pose, Vector3 pos,unsigned duration=shotMs){
        if(cancel)return lang::cancel();
        if(elapsed>=duration)return lang::end();
        if(!valid)return lang::invalid();
        float x=pos.x-pose.origin.x,y=pos.y-pose.origin.y,z=pos.z-pose.origin.z;
        float d=x*x+y*y;
        if(!(d<9.f && fabsf(z)<2.5f))return lang::frame();
        const char* issue=!connected?lang::pad():!driver?lang::driver():!passenger?lang::passenger():
            !camera?lang::camera():d>2.25f || fabsf(z)>1.2f?lang::moving():nullptr;
        if(!issue){pending=false;return nullptr;}
        if(!pending){since=elapsed;pending=true;}
        return elapsed-since>=750?issue:nullptr;
    }
};
