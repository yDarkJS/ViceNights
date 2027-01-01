#pragma once
struct Companion {
    Entity group{},original{};
    Ped leader{};
    uint64_t leaderModel=0;
    static Ped groupLeader(Entity g){
        constexpr uint64_t getLeader=0x2A016C13A3319724ull;
        return nativeExists(getLeader)?vh::invoke<Ped>(getLeader,g):Ped{};
    }
    enum class Status { Ready, Leader, Protected, Own, Unclear, Missing };
    static constexpr uint64_t getMember=0x30DC1268AEBAAB7Cull;
    static Ped slot(Entity g,int i){
        if(!nativeExists(getMember))return {};
        Ped q=vh::invoke<Ped>(getMember,g,i);
        if(q.valid()&&doesEntityExist(q)&&getPedGroupIndex(q)==g)return q;
        return {};
    }
    static bool safeHead(Ped q,Ped driver){
        return q.valid()&&q!=driver&&doesEntityExist(q)&&!isPedAPlayer(q)&&
            !isEntityAMissionEntity(q)&&!isPedDeadOrDying(q);
    }
    static Status inspectGroup(Ped p,Ped driver,Entity& old,Ped& head){
        if(!nativeExists(nid::GET_PED_GROUP_INDEX)||!nativeExists(nid::DOES_GROUP_EXIST))
            return Status::Missing;
        old=getPedGroupIndex(p);
        // An ambient pair may be flagged as grouped without a script group.
        // Never remove a ped from an unidentified group. Try direct enrollment.
        if(!doesGroupExist(old)){old=Entity{};return Status::Ready;}
        if(old==getPedGroupIndex(driver))return Status::Own;
        if(isEntityAMissionEntity(p))return Status::Protected;
        head=groupLeader(old);
        if(head==p)return Status::Leader;
        if(head.valid()&&doesEntityExist(head)){
            if(!safeHead(head,driver))return Status::Protected;
            // Matching group handles for the ped and its leader are sufficient.
            if(getPedGroupIndex(head)==old||isPedGroupMember(p,old))return Status::Ready;
        }else{
            // If the leader lookup is empty, require a verified follower
            // slot and a second live member as a restoration anchor.
            bool listed=false;
            head=Ped{};
            for(int i=0;i<7;++i){
                Ped other=slot(old,i);
                if(other==p)listed=true;
                else if(safeHead(other,driver))head=other;
            }
            if(listed&&head.valid())return Status::Ready;
        }
        return Status::Unclear;
    }
    static Status status(Ped p,Ped driver){
        Entity old{};Ped head{};
        return inspectGroup(p,driver,old,head);
    }
    static bool eligible(Ped p,Ped driver){return status(p,driver)==Status::Ready;}
    template<class Fn> static void peers(Ped focus,Ped driver,Fn inspect){
        if(!focus.valid()||!doesEntityExist(focus)||!isEntityAPed(focus))return;
        auto g=getPedGroupIndex(focus);
        if(!doesGroupExist(g)||g==getPedGroupIndex(driver))return;
        for(int i=0;i<7;++i){
            Ped q=slot(g,i);
            if(q.valid()&&q!=focus)inspect(q);
        }
    }
    bool anchored=false;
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
           (anchored?(!groupLeader(original).valid()&&getPedGroupIndex(leader)==original):
                     groupLeader(original)==leader)&&!isPedDeadOrDying(leader)&&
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
        if(inspectGroup(ped,driver,old,head)!=Status::Ready||old==playerGroup)return false;
        group=playerGroup;passenger=ped;model=getEntityModel(ped);
        if(old.valid()){
            original=old;leader=head;leaderModel=getEntityModel(head);anchored=!groupLeader(old).valid();
            removePedFromGroup(ped);
            auto after=getPedGroupIndex(ped);
            if(doesGroupExist(after)&&after!=old){leave();return false;}
            // An old handle may linger for the rest of this tick. The final
            // membership check below still forbids ungrouped boarding.
        }
        setPedAsGroupMember(ped,group);
        if(member())return true;
        leave();return false;
    }
    // Only recover the same passenger in the same driver group.
    bool restore(Ped driver){
        if(!matches()||!doesGroupExist(group)||!(getPedGroupIndex(driver)==group))return false;
        if(member())return true;
        if(doesGroupExist(getPedGroupIndex(passenger)))return false;
        setPedAsGroupMember(passenger,group);
        return member();
    }
    bool inCombat(){
        constexpr uint64_t combat=0x9959D871B7A60E03ull;
        return matches() && nativeExists(combat) && vh::invoke<BOOL>(combat,passenger,Entity{});
    }
};
