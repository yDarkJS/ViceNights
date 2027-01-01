#pragma once
struct Privacy {
    static constexpr uint64_t convertible=0x4393C2F18484220Cull;
    static constexpr uint64_t roof=0xB0FD0B996326BA85ull;
    bool warned=false;
    static bool needsRoof(Vehicle v){
        if(nativeExists(convertible)&&!vh::invoke<BOOL>(convertible,v,TRUE))return false;
        if(!nativeExists(roof))return false;
        int state=vh::invoke<int>(roof,v);
        return state>=1&&state<=3;
    }
    bool warnOnce(bool blocked){
        bool show=blocked&&!warned;
        warned=blocked;
        return show;
    }
};
