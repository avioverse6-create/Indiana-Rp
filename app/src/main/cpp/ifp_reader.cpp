#include "ifp_reader.h"
#include <algorithm>
#include <cstring>
#include <utility>

namespace anim {
namespace {
struct Reader {
 const uint8_t* d;size_t n,p=0;
 bool has(size_t s)const{return p<=n&&s<=n-p;}
 bool u32(uint32_t&v){if(!has(4))return false;v=uint32_t(d[p])|(uint32_t(d[p+1])<<8)|(uint32_t(d[p+2])<<16)|(uint32_t(d[p+3])<<24);p+=4;return true;}
 bool i16(int16_t&v){if(!has(2))return false;uint16_t u=uint16_t(d[p])|uint16_t(d[p+1])<<8;std::memcpy(&v,&u,2);p+=2;return true;}
 std::string str(size_t nbytes){if(!has(nbytes))return {};size_t len=0;while(len<nbytes&&d[p+len])++len;std::string s(reinterpret_cast<const char*>(d+p),len);p+=nbytes;return s;}
};
}
Package loadAnp3(const uint8_t* data,size_t size){
 Package out;
 if(!data||size<36||std::memcmp(data,"ANP3",4)!=0){out.error="IFP must be a GTA SA ANP3 package";return out;}
 Reader r{data,size,4};uint32_t fileSize=0,count=0;
 if(!r.u32(fileSize)||!r.has(24)){out.error="Truncated ANP3 header";return out;}
 out.name=r.str(24);
 if(!r.u32(count)||count>10000){out.error="Invalid ANP3 animation count";return out;}
 out.clips.reserve(count);
 for(uint32_t ai=0;ai<count;ai++){
  if(!r.has(36)){out.error="Truncated ANP3 animation header";out.clips.clear();return out;}
  Clip clip;clip.name=r.str(24);uint32_t bones=0,dataBytes=0,unknown=0;
  if(!r.u32(bones)||!r.u32(dataBytes)||!r.u32(unknown)||bones>512){out.error="Invalid ANP3 animation metadata";out.clips.clear();return out;}
  size_t dataStart=r.p;
  for(uint32_t bi=0;bi<bones;bi++){
   if(!r.has(36)){out.error="Truncated ANP3 bone header";out.clips.clear();return out;}
   BoneTrack track;std::string boneName=r.str(24);uint32_t type=0,frames=0,boneId=0;
   if(!r.u32(type)||!r.u32(frames)||!r.u32(boneId)||frames>20000||(type!=3&&type!=4)){out.error="Unsupported or invalid ANP3 bone track";out.clips.clear();return out;}
   track.boneId=static_cast<int32_t>(boneId);track.keys.reserve(frames);
   for(uint32_t fi=0;fi<frames;fi++){
    int16_t qx,qy,qz,qw,tm,tx=0,ty=0,tz=0;
    if(!r.i16(qx)||!r.i16(qy)||!r.i16(qz)||!r.i16(qw)||!r.i16(tm)||(type==4&&(!r.i16(tx)||!r.i16(ty)||!r.i16(tz)))){
     out.error="Truncated ANP3 keyframe data";out.clips.clear();return out;
    }
    Key key;key.time=float(tm)/60.0f;
    key.rotation={float(qx)/4096.0f,float(qy)/4096.0f,float(qz)/4096.0f,float(qw)/4096.0f};
    key.translation={float(tx)/4096.0f,float(ty)/4096.0f,float(tz)/4096.0f};
    track.keys.push_back(key);clip.duration=std::max(clip.duration,key.time);
   }
   clip.tracks.push_back(std::move(track));
  }
  if(dataBytes&&r.p-dataStart>dataBytes){out.error="ANP3 animation data exceeds declared size";out.clips.clear();return out;}
  out.clips.push_back(std::move(clip));
 }
 return out;
}
}
