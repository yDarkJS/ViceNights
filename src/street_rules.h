#pragma once
struct StreetRules {
    static bool night(int h){return h>=0&&h<24&&(h>=21||h<5);}
    static bool site(float d2,float z,float ahead){
        return d2>=18*18 && d2<=55*55 && z>-2.8f && z<2.8f && ahead>=-4.f;
    }
    unsigned last=0;
    bool cooling=false;
    bool ready(unsigned now)const{return !cooling||now-last>=60000u;}
    void placed(unsigned now){cooling=true;last=now;}
};
