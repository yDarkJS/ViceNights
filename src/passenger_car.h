#pragma once
namespace vehicleFilter {
constexpr uint64_t vehicleClass=0xB9A1D69F41F0839Eull;
constexpr uint64_t bike=0xDEDA33888CCE42E0ull,boat=0xA48BC4EA86630383ull;
constexpr uint64_t jetSki=0xB9874E62FB539C94ull,plane=0x535078529427C5E3ull;
constexpr uint64_t heli=0x6241EB3F464A92E9ull,bicycle=0xD7CA5AE9D45F5198ull;
constexpr uint64_t quad=0xEAFCEB0E8164EABFull;
inline bool matches(uint64_t test,uint64_t model){
    return nativeExists(test)&&vh::invoke<BOOL>(test,model);
}
inline bool allowed(Vehicle v){
    if(!v.valid()||!doesEntityExist(v))return false;
    const auto key=nativeExists(nid::GET_ENTITY_MODEL)?getEntityModel(v):0ull;
    if(key){
        if(matches(boat,key)||matches(jetSki,key)||matches(plane,key)||matches(heli,key))return false;
        // Some bike predicates also cover pedal cycles or quads.
        if(matches(bicycle,key)||matches(quad,key))return true;
        if(matches(bike,key))return false;
    }
    if(!nativeExists(vehicleClass))return true;
    const int category=vh::invoke<int>(vehicleClass,v);
    return category!=8&&category!=14&&category!=15&&category!=16;
}
}
