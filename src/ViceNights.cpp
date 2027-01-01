#include "natives.h"
using namespace ostim;
using namespace ostim::nat;
constexpr uint64_t seatId=0x8F49AC9944BF22DDull,speedId=0x5ACC207E04945AEFull;
static Ped seat(Entity v,int i){return vh::invoke<Ped>(seatId,v,i);}
static bool stopped(Entity v){return vh::invoke<float>(speedId,v)<0.25f;}
extern "C" __declspec(dllimport) int worldGetAll(int,Entity*,int);
#include "companion.h"
#include "selection.h"
constexpr uint64_t aimId=0xE3C5BF3D6B74C6CBull;
constexpr uint64_t forwardId=0xA44F6468DBED263Full;
constexpr uint64_t angularId=0x6C024422F1CAC1EAull;
#include "shot.h"
static int fixedView(Entity v, ShotPose& pose){
    if(!nativeExists(forwardId)||!makePose(getEntityCoords(v),vh::invoke<Vector3>(forwardId,v),pose))return 0;
    int c=createCamera(joaat("DEFAULT_SCRIPTED_CAMERA"),false);
    if(!doesCamExist(c))return 0;
    setCamCoord(c,pose.eye);
    setCamRot(c,pose.rot);
    setCamFov(c,52.f);
    if(nativeExists(aimId))vh::invoke<void>(aimId,c,pose.aim);
    // Keep the camera inactive until payment succeeds.
    return c;
}
#include "controls.h"
#include "ride.h"
#include "payment.h"
static bool inRange(Entity p, Entity v){
    if(!candidate(p))return false;
    auto a=getEntityCoords(p),b=getEntityCoords(v);
    float x=a.x-b.x,y=a.y-b.y,z=a.z-b.z;
    return x*x+y*y+z*z<=100.f && fabsf(z)<2.5f;
}
#include "ui.h"
#include "boarding.h"
#include "notice.h"
#include "vehicle.h"
#include "parking.h"
#include "animation.h"
#include "privacy.h"
#include "passenger_car.h"
#include "observers.h"
#include "relation.h"
#include "spawn.h"

static void VISE_CALL tick(void* user,double){
    const auto host=static_cast<const vise_host_api_v1*>(user);
    static bool ready=false,disabled=false;
    if(disabled)return;
    if(!ready){
    const uint64_t needed[]={seatId,speedId,nid::GET_PED_NEARBY_PEDS,nid::IS_ENTITY_A_MISSION_ENTITY,
        nid::TASK_ENTER_VEHICLE,nid::TASK_LEAVE_VEHICLE,nid::CREATE_CAMERA,nid::SET_CAM_COORD,
        nid::SET_CAM_ROT,nid::SET_CAM_FOV,nid::SET_CAM_ACTIVE,nid::RENDER_SCRIPT_CAMS,
        nid::DESTROY_CAM,nid::DOES_CAM_EXIST,nid::IS_VEHICLE_SEAT_FREE};
    for(auto id:needed) if(!nativeExists(id)){
        showNotification(lang::loader());disabled=true;return;
    }
    ready=true;
    }
    static bool announced=false;
    static ShotPose pose{}; static bool rock=false;
    static Notice notice;
    static Boarding boarding;static CarStatus vehicle;
    static SceneParking parking;
    static Privacy privacy;
    static Search search;
    static nightlife::Scan scan;
    static vn::AnimationBridge<> animations;
    static Ride ride; static Payment gate; static ShotGuard guard;
    enum State{Idle,Select,Board,Waiting,Shot,Exit};static State state=Idle;
    static Entity v{},p{},me{};static int cam=0;static Controls input;static DWORD start=0;
    do {
        VhPad pad{};bool ok=getPadState(&pad)!=0;
        input.tick(pad.buttons,ok);
        if(!announced && playerPedId().valid()){
            showNotification(ok?lang::shortcut():lang::noPad());
            announced=true;
        }
        DWORD now=GetTickCount(),dt=now-start;
        static Relationship relation;relation.poll(now);
        if(state==Idle && boarding.owner.valid()){boarding.release();vehicle.end();}
        constexpr uint64_t phoneTask=0x7D0DA88AD501AD08ull;
        bool riding=state==Board||state==Waiting||state==Shot;
        bool phone=riding&&ride.phoneBusy(now,me.valid()&&doesEntityExist(me)&&
            nativeExists(phoneTask)&&vh::invoke<BOOL>(phoneTask,me,TRUE));
        if(phone){
            input.cancel=false;input.confirm=false;gate.armed=false;menu.open=false;
        }
        // Keep the actual greeting available. Reserve subsequent interaction buttons.
        if(!phone&&(state==Board||state==Shot||
           (state==Waiting && ((pad.buttons&0x3000) || (doesEntityExist(v)&&stopped(v))))))
            blockGameInput(VH_BLOCK_PAD_NAV);
        bool combat=(state==Board||state==Waiting||state==Shot)&&boarding.companion.inCombat();
        if(combat){
            boarding.release();vehicle.end();
            if(state!=Shot){state=Idle;continue;}
        }
        bool spawn=false;
        if(menu.update(pad.buttons,ok,state==Idle||(!phone&&state==Waiting&&doesEntityExist(v)&&doesEntityExist(p)&&!isPedDeadOrDying(p)&&playerPedId()==me&&stopped(v)&&seat(v,0)==p&&seat(v,-1)==me),spawn)){
            blockGameInput(VH_BLOCK_PAD_NAV);
            gate.armed=false;
            if(menu.open){
                static Vehicle last{};
                static nightlife::Rating current{};
                static unsigned readAt=0;
                static bool blocked=false;
                Ped player=playerPedId();
                Vehicle car=player.valid()&&isPedInAnyVehicle(player)?getVehiclePedIsUsing(player):Vehicle{};
                if(!car.valid()||!doesEntityExist(car)){last=Vehicle{};settings();}
                else{
                    if(car!=last||now-readAt>=400){
                        last=car;readAt=now;blocked=!vehicleFilter::allowed(car);
                        if(!blocked)current=nightlife::rating(car);
                    }
                    settings(blocked?nullptr:&current,blocked);
                }
            }
            if(spawn){
                if(state==Idle)requestPassenger(host);
                else showNotification(lang::occupied());
            }
            continue;
        }
        if(state==Idle){
            if(!input.call||!isNight())continue;
            if(!menu.enabled||busy)continue;

            me=playerPedId(); if(!me.valid()||!isPedInAnyVehicle(me))continue;
            v=getVehiclePedIsUsing(me);
            if(!v.valid()||!doesEntityExist(v)||seat(v,-1)!=me)continue;
            if(!vehicleFilter::allowed(v)){notice.vehicleBlocked(now);continue;}
            if(!stopped(v)){showNotification(lang::park());continue;}
            if(isCinematicCamRendering()){showNotification(lang::cinematic());continue;}
            if(!isVehicleSeatFree(v,0)){showNotification(lang::occupied());continue;}
            p=Entity{};
            search=Search{};state=Select;start=now;dt=0;
        }
        if(state==Select){
            if(input.cancel || input.mock || !doesEntityExist(v) || playerPedId()!=me ||
               seat(v,-1)!=me || !stopped(v) || !isVehicleSeatFree(v,0) ||
               isPedDeadOrDying(me) || isCinematicCamRendering()){
                state=Idle;continue;
            }
            if(dt>5000){state=Idle;continue;}
            Entity target{};
            if(getPlayerInteractionTargetEntity(target))p=target;
            if((!input.greet&&!search.tries)||!search.ready(now))continue;
            if(!vehicleFilter::allowed(v)){notice.vehicleBlocked(now);state=Idle;continue;}
            if(!isNight()){state=Idle;continue;}
            Ped selected=pickPassenger(p,me,v,&search.reason);
            if(!selected.valid()){
                if(search.retry(now))continue;
                showNotification(search.reason==Miss::Leader?lang::leaderBlocked():
                    search.reason==Miss::ProtectedGroup?lang::protectedGroup():
                    search.reason==Miss::OwnGroup?lang::ownGroup():
                    search.reason==Miss::Missing?lang::loader():
                    search.reason==Miss::Group?lang::groupBusy():
                    search.reason==Miss::Model?lang::unknownModel():
                    search.reason==Miss::Protected?lang::protectedPed():
                    search.reason==Miss::Busy?lang::busyPed():lang::none());
                state=Idle;continue;
            }
            p=selected;
            blockGameInput(VH_BLOCK_PAD_NAV);
            if(Privacy::needsRoof(v)){
                notice.requestPrivacy(now);state=Idle;continue;
            }
            privacy=Privacy{};
            static unsigned session=0;
            if(!session)session=now|1u;
            if(!invites::accepts(p.a,p.b,getEntityModel(p),session,menu.influence?nightlife::adjusted(v,menu.chance):menu.chance)){
                showNotification(lang::declined());
                state=Idle;continue;
            }
            vehicle.start(v,me);
            bool joined=boarding.begin(p,v,me);
            notice.show(joined,GetTickCount());
            if(!joined){
                vehicle.end();
                state=Idle;continue;
            }
            ride=Ride{};state=Board;start=now;continue;
        }
        bool valid=doesEntityExist(v)&&doesEntityExist(p)&&!isPedDeadOrDying(p);
        bool parked=valid&&stopped(v);
        bool aboard=valid&&seat(v,0)==p;
        if(state==Exit){
            if(!valid||!boarding.companion.matches()||(!aboard&&!isPedInAnyVehicle(p))){
                boarding.release();vehicle.end();state=Idle;continue;
            }
            if(!aboard && getVehiclePedIsUsing(p)!=v){
                boarding.release();vehicle.end();state=Idle;continue;
            }
            if(parked && aboard && (dt>=4000 || !start)){
                vehicle.check();
                taskLeaveVehicle(p,v);start=now;
            }
            continue;
        }
        if(state==Shot){
            bool driver=valid && playerPedId()==me && seat(v,-1)==me && !isPedDeadOrDying(me);
            const char* reason=guard.check(dt,valid,combat || (ok && input.cancel),ok||phone,driver,aboard,
                doesCamExist(cam),pose,valid?getEntityCoords(v):Vector3{},menu.ms());
            if(!reason){
                parking.hold();
                if(!guard.pending)animations.update(dt);
                if(!guard.pending && rock && dt>=350 && dt<menu.ms()-350){
                    auto w=rollRate(pose,dt,menu.ms());w.x*=menu.gain();w.y*=menu.gain();
                    vh::invoke<void>(angularId,v,w);
                }
                continue;
            }
            bool completed=!combat && dt>=menu.ms() && ok && !input.cancel && valid && aboard && driver &&
                !guard.pending && doesCamExist(cam) && gate.spent;
            animations.finish(completed);
            parking.end();
            renderScriptCams(false);
            if(doesCamExist(cam)){setCamActive(cam,false);destroyCam(cam);}
            cam=0;
            if(completed)relation.finish(now);
            if(dt<menu.ms() && !(ok && input.cancel)){
                char msg[112];sprintf_s(msg,lang::interrupted(),dt*.001f,reason);
                showNotification(msg);
            }
            vehicle.check();
            state=valid?Exit:Idle;start=0;continue;
        }
        // Never use vehicle speed or the confirmation overlay to decide whether
        // an existing ride should be dismissed.
        bool abort=!valid||playerPedId()!=me||seat(v,-1)!=me||isPedDeadOrDying(me)||
                   (ok&&input.cancel);
        if(!abort&&ride.holdForCall(now,phone,aboard))continue;
        if(!abort){
            bool member=boarding.companion.member();
            bool lostSeat=state==Waiting&&!aboard;
            if(!member||lostSeat||!ok){
                gate.armed=false;
                if(ride.transientLoss(now,true,phone))continue;
                if(!member&&aboard&&boarding.companion.restore(me))member=true;
                if(!member)showNotification(lang::lost());
                abort=!member||lostSeat||!ok;
            }else ride.transientLoss(now,false,phone);
        }
        if(!abort&&state==Board){
            const auto entry=Ride::entry(aboard,aboard&&isPedSittingInAnyVehicle(p),dt);
            if(entry==Ride::Entry::Wait){
                if(!aboard&&parked&&!phone)boarding.check(v,dt);
                continue;
            }
            if(entry==Ride::Entry::Seated){
                vehicle.check();state=Waiting;scan={};gate=Payment{};continue;
            }
            showNotification(lang::boardFailed());
        }
        if(!abort&&state==Waiting&&aboard){
            bool offer=Ride::canOffer(parked,isPedSittingInAnyVehicle(p),phone,isCinematicCamRendering(),ok);
            if(offer){
                bool blocked=Privacy::needsRoof(v);
                if(privacy.warnOnce(blocked))notice.requestPrivacy(now);
                if(blocked)offer=false;
                else {
                    notice.clearPrivacy();
                    if(menu.smart){
                        if(scan.due(now,input.confirm)){
                            scan.spot=nightlife::inspect(me,p,v);
                            scan.last=now;scan.fresh=true;
                        }
                        if(scan.spot!=nightlife::Spot::Clear){
                            offer=false;
                            prompt(scan.spot==nightlife::Spot::Police?lang::policeNear():
                                   scan.spot==nightlife::Spot::Traffic?lang::traffic():lang::privatePlace());
                        }
                    }else scan.fresh=false;
                    if(offer)prompt();
                }
            }
            if(!offer&&(!parked||phone||!ok))scan.fresh=false;
            if(!gate.pressed(offer,pad.buttons,input.confirm))continue;
            if(!vehicleFilter::allowed(v)){
                notice.vehicleBlocked(now);gate=Payment{};state=Exit;start=0;continue;
            }
            int prepared=fixedView(v,pose);
            if(!prepared){showNotification(lang::noCamera());continue;}
            const auto result=gate.pay(host,menu.cost());
            if(result!=Paid){
                destroyCam(prepared);
                showNotification(result==Low?lang::low():lang::failed());
                state=Exit;start=0;continue;
            }
            parking.begin(v,me);
            cam=prepared;
            setCamActive(cam,true);renderScriptCams(true);
            bool custom=animations.begin({me,p,v,menu.ms()});
            rock=!custom && menu.gain()>0 && nativeExists(angularId);
            guard=ShotGuard{};state=Shot;start=GetTickCount();continue;
        }
        if(state==Board&&!aboard&&valid&&candidate(p)&&!isEntityAMissionEntity(p))clearPedTasks(p);
        if(!aboard){boarding.release();vehicle.end();}
        state=aboard?Exit:Idle;start=0;
    }while(false);
    notice.draw(GetTickCount(),menu.open);
}
extern "C" __declspec(dllexport) vise_status_t VISE_CALL vise_plugin_init(const vise_host_api_v1* host,vise_plugin_info_v1* info){
    if(!host || !info || host->abi_major!=1 || info->size<sizeof(*info) ||
       host->size<offsetof(vise_host_api_v1,invoke_native)+sizeof(host->invoke_native) ||
       !host->invoke_native || !host->register_tick) return VISE_ERR_INVALID_ARG;
    info->abi_major=1; info->abi_minor=host->abi_minor;
    info->name={"ViceNights",10}; info->version={"0.33",4}; info->author={"PedroModz",9};
    static vise_handle_t h{};
    return host->register_tick(host->ctx,tick,const_cast<vise_host_api_v1*>(host),&h);
}
