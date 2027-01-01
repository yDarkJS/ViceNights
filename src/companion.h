#pragma once
struct Companion {
    Entity group{},original{};
    Ped leader{};
    uint64_t leaderModel=0;
    static Ped groupLeader(Entity g){
        constexpr uint64_t getLeader=0x2A016C13A3319724ull;
        return nativeExists(getLeader)?vh::invoke<Ped>(getLeader,g):Ped{};
    }
    // Leave the leader and protected groups intact.
    static bool origin(Ped p,Ped driver,Entity& old,Ped& head){
        old=getPedGroupIndex(p);
        if(!doesGroupExist(old)){
            old=Entity{};
            return !vh::invoke<BOOL>(nid::IS_PED_IN_GROUP,p,0);
        }
        if(old==getPedGroupIndex(driver)||isEntityAMissionEntity(p))return false;
        head=groupLeader(old);
        return head.valid()&&head!=p&&head!=driver&&doesEntityExist(head)&&
            !isPedAPlayer(head)&&!isEntityAMissionEntity(head)&&!isPedDeadOrDying(head)
            &&isPedGroupMember(p,old);
    }
    static bool eligible(Ped p,Ped driver){
        Entity old{};Ped head{};
        return nativeExists(nid::IS_PED_IN_GROUP)&&origin(p,driver,old,head);
    }
    Ped passenger{};
    uint64_t model=0;
    bool matches(){
        return passenger.valid() && doesEntityExist(passenger) && getEntityModel(passenger)==model;
    }
    bool member(){
        return group.valid() && matches() && doesGroupExist(group) &&
            (isPedGroupMember(passenger,group) || getPedGroupIndex(passenger)==group);
    }
    void leave(){
        if(member())removePedFromGroup(passenger);
        if(original.valid()&&matches()&&doesGroupExist(original)&&
           doesEntityExist(leader)&&getEntityModel(leader)==leaderModel&&
           groupLeader(original)==leader&&!isPedDeadOrDying(leader)&&
           !doesGroupExist(getPedGroupIndex(passenger))&&
           !vh::invoke<BOOL>(nid::IS_PED_IN_GROUP,passenger,0))
            setPedAsGroupMember(passenger,original);
        *this=Companion{};
    }
    bool join(Ped ped,Ped driver){
        leave();
        const uint64_t required[]={nid::GET_PED_GROUP_INDEX,nid::IS_PED_IN_GROUP,
            nid::IS_PED_GROUP_MEMBER,nid::DOES_GROUP_EXIST,nid::SET_PED_AS_GROUP_MEMBER,
            nid::REMOVE_PED_FROM_GROUP};
        for(auto id:required)if(!nativeExists(id))return false;

        auto playerGroup=getPedGroupIndex(driver);
        constexpr uint64_t groupId=0xCF9B81F4F8A39054ull;
        if(!doesGroupExist(playerGroup)&&nativeExists(groupId))
            playerGroup=vh::invoke<Entity>(groupId,getPlayerIndex());
        if(!doesGroupExist(playerGroup)||isPedGroupMember(ped,playerGroup))return false;
        Entity old{};Ped head{};
        if(!origin(ped,driver,old,head)||old==playerGroup)return false;
        group=playerGroup;passenger=ped;model=getEntityModel(ped);
        if(old.valid()){
            original=old;leader=head;leaderModel=getEntityModel(head);
            removePedFromGroup(ped);
            if(doesGroupExist(getPedGroupIndex(ped))){leave();return false;}
        }
        setPedAsGroupMember(ped,group);
        if(member())return true;
        leave();return false;
    }
    // Only recover the same passenger in the same driver group.
    bool restore(Ped driver){
        if(!matches()||!doesGroupExist(group)||!(getPedGroupIndex(driver)==group))return false;
        if(member())return true;
        if(vh::invoke<BOOL>(nid::IS_PED_IN_GROUP,passenger,0)||
           doesGroupExist(getPedGroupIndex(passenger)))return false;
        setPedAsGroupMember(passenger,group);
        return member();
    }
    bool inCombat(){
        constexpr uint64_t combat=0x9959D871B7A60E03ull;
        return matches() && nativeExists(combat) && vh::invoke<BOOL>(combat,passenger,Entity{});
    }
};
