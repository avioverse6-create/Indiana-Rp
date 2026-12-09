#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace anim {
struct Vec3 { float x=0,y=0,z=0; };
struct Quat { float x=0,y=0,z=0,w=1; };
struct Key { float time=0; Vec3 translation{}; Quat rotation{}; };
struct BoneTrack { int32_t boneId=-1; std::vector<Key> keys; };
struct Clip { std::string name; float duration=0; std::vector<BoneTrack> tracks; };
struct Pose { Vec3 translation{}; Quat rotation{}; };
struct Player {
    const Clip* current=nullptr;
    const Clip* next=nullptr;
    float time=0, nextTime=0, blend=0, blendDuration=.18f;
    bool looping=true;
    void play(const Clip* clip,bool loop=true,float blendSeconds=.18f);
    void update(float dt);
    Pose sample(size_t track) const;
};
}
