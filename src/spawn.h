static bool busy=false;

static unsigned choice=0;
static void VISE_CALL makePassenger(void*){
    constexpr uint64_t keys[]={0x56B067BC55B53E42ull,0xFCEB0D55B80DCC92ull,0xE40E6405A4E8DE3Cull};
    auto me=playerPedId();
    bool success=false;
    if(me.valid() && !isPedDeadOrDying(me) && nativeExists(forwardId)){
        bool car=isPedInAnyVehicle(me);
        Entity base=car?getVehiclePedIsUsing(me):me;
        if(base.valid()&&doesEntityExist(base)&&(!car||stopped(base))){
            Vector3 pos=getEntityCoords(me),dir=vh::invoke<Vector3>(forwardId,base);
            float len=dir.x*dir.x+dir.y*dir.y;
            if(len>.7f&&len<1.2f){
                pos.x+=car?3.5f*dir.y:3.f*dir.x;
                pos.y+=car?-3.5f*dir.x:3.f*dir.y;
                Ped out{};
                if(spawnPed(keys[choice],pos,0.f,&out)&&out.valid()){
                    generated=out;success=true;
                }
            }
        }
    }
    showNotification(success?lang::created():lang::spawnFailed());
    busy=false;
}
static void requestPassenger(const vise_host_api_v1* host){
    if(busy)return;
    if(generated.valid()&&doesEntityExist(generated)&&!isPedDeadOrDying(generated)){
        auto a=getEntityCoords(generated),b=getEntityCoords(playerPedId());
        float x=a.x-b.x,y=a.y-b.y;
        if(x*x+y*y<400.f){showNotification(lang::nearby());return;}
    }
    if(host->size<offsetof(vise_host_api_v1,register_script)+sizeof(host->register_script)||!host->register_script){
        showNotification(lang::noSpawner());return;
    }
    choice=menu.model;busy=true;
    static vise_handle_t handle{};
    if(host->register_script(host->ctx,makePassenger,nullptr,&handle)!=VISE_OK){
        busy=false;showNotification(lang::noSpawner());
    }
}
