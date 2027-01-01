#pragma once
#include "types.h"
#include <cmath>
struct ShotPose {Vector3 origin,axis,eye,aim,rot;};
static bool makePose(Vector3 a,Vector3 f,ShotPose& p){
    float len=sqrtf(f.x*f.x+f.y*f.y);
    if(!(len>.75f && len<1.25f && fabsf(f.z)<.45f))return false;
    float x=f.x/len,y=f.y/len;
    p.origin=a;
    p.axis={x,y,0,0};
    // Keep the original viewing distance but favor the rear bodywork.
    // Project the road grade once so the fixed camera clears uphill pavement.
    constexpr float rear=5.60f,side=2.75f,height=.53f;
    float grade=f.z/len;
    p.eye={a.x-rear*x+side*y,a.y-rear*y-side*x,a.z+height-rear*grade,0};
    p.aim={a.x,a.y,a.z+.25f,0};
    float dx=a.x-p.eye.x,dy=a.y-p.eye.y;
    p.rot={atan2f(p.aim.z-p.eye.z,sqrtf(dx*dx+dy*dy)),0,atan2f(-dx,dy),0};
    return std::isfinite(p.rot.x)&&std::isfinite(p.rot.z);
}
static bool nearOrigin(const ShotPose& p,Vector3 a){
    float x=a.x-p.origin.x,y=a.y-p.origin.y,z=a.z-p.origin.z;
    return x*x+y*y<.16f && fabsf(z)<.28f;
}
constexpr unsigned shotMs=30000;
static Vector3 rollRate(const ShotPose& p,unsigned ms,unsigned duration=shotMs){
    if(ms<=350||ms>=duration-350)return {};
    float span=(duration-700)*.001f;
    float t=(ms-350)*.001f, ramp=fminf(1.f,fminf(t,span-t)/.8f);
    float gain=ramp*ramp*(3.f-2.f*ramp);
    float w=.36f*gain*sinf((t-span*.5f)*7.54f);
    return {p.axis.x*w,p.axis.y*w,0,0};
}
