#pragma once
// The physical seat, group and phone states may settle on different frames.
struct Ride {
    bool phoneSeen=false,missing=false;
    unsigned lastPhone=0,missingSince=0;
    bool phoneBusy(unsigned now,bool active){
        if(active){phoneSeen=true;lastPhone=now;}
        if(phoneSeen&&now-lastPhone>=900)phoneSeen=false;
        return phoneSeen;
    }
    bool holdForCall(unsigned now,bool phone,bool aboard){
        if(!phone||!aboard)return false;
        transientLoss(now,false,true);
        return true;
    }
    bool transientLoss(unsigned now,bool lost,bool phone){
        if(!lost){missing=false;return false;}
        if(!missing){missingSince=now;missing=true;}
        return now-missingSince<(phone?3500u:1200u);
    }
    enum class Entry{Wait,Seated,Timeout};
    static Entry entry(bool aboard,bool sitting,unsigned elapsed){
        if(aboard&&sitting)return Entry::Seated;
        return elapsed<21000?Entry::Wait:Entry::Timeout;
    }
    static bool canOffer(bool parked,bool seated,bool phone,bool cinematic,bool connected){
        return parked && seated && !phone && !cinematic && connected;
    }
};
