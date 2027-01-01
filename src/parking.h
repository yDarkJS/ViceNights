#pragma once
// Only active after a paid confirmation. Keep suspension and camera independent.
struct SceneParking {
    static constexpr uint64_t disable=0xF863094301664992ull;
    static constexpr uint64_t running=0xD33613CFE552CF8Aull, engine=0x3465D18749B305EBull;
    static constexpr uint64_t braked=0x2BDACD959D4223F0ull, brake=0x3B1668EF6E41AE51ull;
    Vehicle car{};
    Ped driver{};
    uint64_t model=0;
    bool useEngine=false,useBrake=false,wasRunning=false,wasBraked=false;
    bool sameCar() const {
        return car.valid()&&doesEntityExist(car)&&getEntityModel(car)==model;
    }
    void begin(Vehicle v,Ped me){
        car=v;driver=me;model=getEntityModel(v);
        useEngine=nativeExists(running)&&nativeExists(engine);
        useBrake=nativeExists(braked)&&nativeExists(brake);
        wasRunning=useEngine&&vh::invoke<BOOL>(running,v);
        wasBraked=useBrake&&vh::invoke<BOOL>(braked,v);
        hold();
    }
    void hold(){
        if(!sameCar()||playerPedId()!=driver||seat(car,-1)!=driver)return;
        if(nativeExists(disable)){
            vh::invoke<void>(disable,0,0x5B9FD4E2u,FALSE); // accelerate
            vh::invoke<void>(disable,0,0x6E1F639Bu,FALSE); // brake / reverse
        }
        if(useBrake&&!vh::invoke<BOOL>(braked,car))vh::invoke<void>(brake,car,TRUE);
        // Do not permanently disable automatic ignition.
        if(useEngine&&vh::invoke<BOOL>(running,car))
            vh::invoke<void>(engine,car,FALSE,TRUE,FALSE);
    }
    void end(){
        if(sameCar()){
            if(useBrake&&bool(vh::invoke<BOOL>(braked,car))!=wasBraked)
                vh::invoke<void>(brake,car,wasBraked?TRUE:FALSE);
            if(useEngine&&playerPedId()==driver&&seat(car,-1)==driver&&
               bool(vh::invoke<BOOL>(running,car))!=wasRunning)
                vh::invoke<void>(engine,car,wasRunning?TRUE:FALSE,TRUE,FALSE);
        }
        *this=SceneParking{};
    }
};
