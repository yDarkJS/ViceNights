#pragma once
namespace vn {
struct Scene {
    Ped driver,passenger;
    Vehicle car;
    unsigned durationMs;
};
// Source extension point. Replace these methods in a custom build.
// Begin returns true only when the adapter owns the motion for this scene.
// An adapter returning false must release any resources it allocated.
struct AnimationAdapter {
    bool begin(const Scene&){return false;}
    void update(const Scene&,unsigned elapsedMs){}
    void finish(const Scene&,bool completed){}
};
template<class Adapter=AnimationAdapter>
struct AnimationBridge {
    Adapter adapter{};
    Scene scene{};
    bool active=false;
    bool begin(Scene next){
        finish(false);
        scene=next;
        active=adapter.begin(scene);
        return active;
    }
    void update(unsigned elapsedMs){
        if(active)adapter.update(scene,elapsedMs);
    }
    void finish(bool completed){
        if(active){
            active=false;
            adapter.finish(scene,completed);
        }
        scene=Scene{};
    }
};
}
