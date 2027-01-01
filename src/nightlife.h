#pragma once
#include <cmath>
namespace nightlife {
struct Rating {
    int cls=-1;
    bool premium=false,damaged=false;
    int bonus()const{
        return cls==7?30:cls==6?20:cls==2&&premium?15:cls==1&&premium?10:
            (cls==10||cls==20)?-15:0;
    }
    unsigned finalChance(unsigned base,bool enabled=true)const{
        if(!enabled||base==0||base>=100)return base;
        int result=int(base)+bonus()-(damaged?25:0);
        return result<0?0:result>100?100:unsigned(result);
    }
};
enum class Spot { Clear, Public, Police, Traffic };
struct Scan {
    bool fresh=false;
    unsigned last=0;
    Spot spot=Spot::Clear;
    bool due(unsigned now,bool confirm)const{return !fresh||now-last>=400||confirm;}
};
inline Spot observer(float d2,float dz,bool cop,bool moving,bool facing,bool visible){
    if(!visible||fabsf(dz)>3.5f||d2>324.f)return Spot::Clear;
    if(cop)return Spot::Police;
    if(moving)return d2<=64.f?Spot::Traffic:Spot::Clear;
    if(d2<=25.f||(d2<=144.f&&facing))return Spot::Public;
    return Spot::Clear;
}
}
