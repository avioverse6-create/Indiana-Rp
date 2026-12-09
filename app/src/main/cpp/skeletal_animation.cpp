#include "skeletal_animation.h"
#include <algorithm>
#include <cmath>

namespace anim {
namespace {
float clamp01(float x){return std::max(0.0f,std::min(1.0f,x));}
Quat normalize(Quat q){float n=std::sqrt(q.x*q.x+q.y*q.y+q.z*q.z+q.w*q.w);if(n<1e-8f)return {};return {q.x/n,q.y/n,q.z/n,q.w/n};}
Quat slerp(Quat a,Quat b,float t){
 float d=a.x*b.x+a.y*b.y+a.z*b.z+a.w*b.w;
 if(d<0){d=-d;b={-b.x,-b.y,-b.z,-b.w};}
 if(d>.9995f)return normalize({a.x+(b.x-a.x)*t,a.y+(b.y-a.y)*t,a.z+(b.z-a.z)*t,a.w+(b.w-a.w)*t});
 float theta=std::acos(std::max(-1.0f,std::min(1.0f,d))),s=std::sin(theta);
 float wa=std::sin((1-t)*theta)/s,wb=std::sin(t*theta)/s;
 return {a.x*wa+b.x*wb,a.y*wa+b.y*wb,a.z*wa+b.z*wb,a.w*wa+b.w*wb};
}
Pose sampleTrack(const BoneTrack& track,float t){
 if(track.keys.empty())return {};
 if(t<=track.keys.front().time)return {track.keys.front().translation,normalize(track.keys.front().rotation)};
 if(t>=track.keys.back().time)return {track.keys.back().translation,normalize(track.keys.back().rotation)};
 auto hi=std::upper_bound(track.keys.begin(),track.keys.end(),t,[](float v,const Key& k){return v<k.time;});
 const Key& b=*hi;const Key& a=*(hi-1);float span=std::max(1e-6f,b.time-a.time),u=clamp01((t-a.time)/span);
 return {{a.translation.x+(b.translation.x-a.translation.x)*u,a.translation.y+(b.translation.y-a.translation.y)*u,a.translation.z+(b.translation.z-a.translation.z)*u},slerp(normalize(a.rotation),normalize(b.rotation),u)};
}
}
void Player::play(const Clip* clip,bool loop,float blendSeconds){
 if(clip==current)return;
 next=clip;nextTime=0;blend=0;blendDuration=std::max(.001f,blendSeconds);looping=loop;
 if(!current){current=next;time=0;next=nullptr;blend=blendDuration;}
}
void Player::update(float dt){
 dt=std::max(0.0f,std::min(dt,.1f));
 auto advance=[&](const Clip* c,float& t){if(!c||c->duration<=0){t=0;return;}t+=dt;if(looping)t=std::fmod(t,c->duration);else t=std::min(t,c->duration);};
 if(next){advance(next,nextTime);blend=std::min(blendDuration,blend+dt);if(blend>=blendDuration){current=next;time=nextTime;next=nullptr;}}
 else advance(current,time);
}
Pose Player::sample(size_t track) const{
 if(!current||track>=current->tracks.size())return {};
 Pose a=sampleTrack(current->tracks[track],time);
 if(!next||track>=next->tracks.size())return a;
 Pose b=sampleTrack(next->tracks[track],nextTime);float u=clamp01(blend/blendDuration);
 return {{a.translation.x+(b.translation.x-a.translation.x)*u,a.translation.y+(b.translation.y-a.translation.y)*u,a.translation.z+(b.translation.z-a.translation.z)*u},slerp(a.rotation,b.rotation,u)};
}
}
