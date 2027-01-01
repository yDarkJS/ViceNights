#include "shot.h"
#include <cassert>
#include <initializer_list>
#include <cstdio>
int main(){
    ShotPose p{};
    Vector3 a{1218,-345,8,0};
    assert(!makePose(a,{},p));
    assert(!makePose(a,{0,0,1,0},p));
    for(int i=0;i<360;++i){
        float r=i*.01745329252f,x=-sinf(r),y=cosf(r);
        assert(makePose(a,{x,y,0,0},p));
        float dx=p.eye.x-a.x,dy=p.eye.y-a.y;
        assert(fabsf(dx*x+dy*y+5.6f)<.001f);
        assert(fabsf(dx*y-dy*x-2.75f)<.001f);
        assert(fabsf(p.eye.z-a.z-.53f)<.001f);
        assert(fabsf(p.aim.z-a.z-.25f)<.001f);
        for(float grade:{-.15f,.15f}){
            ShotPose slope{};
            assert(makePose(a,{x,y,grade,0},slope));
            assert(fabsf(slope.eye.z-a.z+5.6f*grade-.53f)<.001f);
        }
        assert(fabsf(hypotf(dx,dy)-hypotf(4.6f,4.2f))<.01f);
        float d=hypotf(dx,dy);
        assert(fabsf(dx-d*sinf(p.rot.z))<.001f && fabsf(dy+d*cosf(p.rot.z))<.001f);
        assert(fabsf(p.eye.z+d*tanf(p.rot.x)-p.aim.z)<.001f);
        assert(nearOrigin(p,a)&&!nearOrigin(p,{a.x+.5f,a.y,a.z,0}));
        for(int fps:{30,60,120}){
            float angle=0,peak=0;
            for(int n=0;n<=fps*30;n++){
                auto v=rollRate(p,n*1000/fps);
                assert(v.z==0 && fabsf(v.x*y-v.y*x)<.0001f);
                float w=x*v.x+y*v.y;
                assert(fabsf(w)<.361f);
                angle+=w/fps;
                peak=fmaxf(peak,fabsf(angle));
            }
            assert(peak>.04f && peak<.065f && fabsf(angle)<.001f);
        }
    }
    for(int fps:{30,60,120}){
        ShotGuard g;
        for(int frame=0;frame<30*fps;frame++){
            unsigned dt=frame*1000/fps;
            Vector3 q=a;
            q.x+=.56f*sinf(dt*.00754f);q.z+=.31f*cosf(dt*.00754f);
            auto issue=g.check(dt,true,false,frame%fps!=1,true,frame%fps!=3,true,p,q);
            assert(!issue);
        }
        assert(g.check(30000,true,false,true,true,true,true,p,a));
    }
    ShotGuard h;
    assert(h.check(300,true,true,true,true,true,true,p,a));
    assert(!h.check(6500,true,false,true,true,false,true,p,a));
    assert(h.check(7250,true,false,true,true,false,true,p,a));
    assert(h.check(9000,true,false,true,true,true,true,p,{a.x+4,a.y,a.z,0}));
    puts("30s shot, transient input/seat loss, drift, cancellation OK");
    puts("360 rear camera + roll profiles at 30,60,120 fps OK");
}

