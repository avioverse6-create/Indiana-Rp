#include "rw_dff_loader.h"
#include <cstring>
#include <limits>
#include <utility>

namespace rw {
namespace {
constexpr uint32_t CHUNK_STRUCT=0x01, CHUNK_CLUMP=0x10, CHUNK_GEOMETRY=0x0F;
constexpr uint32_t CHUNK_GEOMETRY_LIST=0x1A;
constexpr uint16_t GEOMETRY_TEXTURED=0x0004, GEOMETRY_NORMALS=0x0010,
                   GEOMETRY_NATIVE=0x0100, GEOMETRY_TEXTURED2=0x0080;
struct Chunk { uint32_t id=0; size_t begin=0,end=0,next=0; };
uint32_t u32(const uint8_t* p) {
    return uint32_t(p[0]) | (uint32_t(p[1])<<8) | (uint32_t(p[2])<<16) | (uint32_t(p[3])<<24);
}
uint16_t u16(const uint8_t* p) { return uint16_t(p[0]) | (uint16_t(p[1])<<8); }
float f32(const uint8_t* p) { float v; std::memcpy(&v,p,4); return v; }
bool chunkAt(const uint8_t* data,size_t limit,size_t offset,Chunk& out) {
    if(offset>limit || limit-offset<12) return false;
    uint32_t length=u32(data+offset+4);
    if(length>limit-offset-12) return false;
    out.id=u32(data+offset);out.begin=offset+12;out.end=out.begin+length;out.next=out.end;
    return true;
}
bool parseGeometry(const uint8_t* d,const Chunk& geometry,Geometry& out,std::string& error) {
    Chunk c; bool found=false;
    for(size_t p=geometry.begin;p<geometry.end;) {
        if(!chunkAt(d,geometry.end,p,c)){error="Invalid geometry child chunk";return false;}
        if(c.id==CHUNK_STRUCT){found=true;break;} p=c.next;
    }
    if(!found || c.end-c.begin<16){error="Geometry struct is missing or truncated";return false;}
    const uint8_t* p=d+c.begin;uint16_t flags=u16(p);uint32_t triCount=u32(p+4),vertCount=u32(p+8),morphCount=u32(p+12);
    if(flags&GEOMETRY_NATIVE){error="Native/platform-specific DFF geometry is not supported by this loader";return false;}
    if(morphCount==0 || vertCount==0 || vertCount>1000000 || triCount>2000000){error="Invalid DFF geometry counts";return false;}
    size_t at=c.begin+16;
    auto require=[&](size_t n)->bool { if(n>c.end-at)return false;return true; };
    if(flags&0x0008){if(!require(size_t(vertCount)*4)){error="Truncated vertex colors";return false;}at+=size_t(vertCount)*4;}
    unsigned uvSets=(flags&GEOMETRY_TEXTURED2)?2u:((flags&GEOMETRY_TEXTURED)?1u:0u);
    for(unsigned set=0;set<uvSets;set++){
        if(!require(size_t(vertCount)*8)){error="Truncated texture coordinates";return false;}
        if(set==0){out.uv0.resize(vertCount);for(uint32_t i=0;i<vertCount;i++){out.uv0[i]={f32(d+at+i*8),f32(d+at+i*8+4)};}}
        at+=size_t(vertCount)*8;
    }
    if(!require(size_t(triCount)*8+24)){error="Truncated triangle or morph-target header";return false;}
    out.triangles.resize(triCount);
    for(uint32_t i=0;i<triCount;i++){
        const uint8_t* t=d+at+i*8;
        // RenderWare stores vertex2, vertex1, material, vertex3.
        out.triangles[i]={u16(t+2),u16(t),u16(t+6),u16(t+4)};
    }
    at+=size_t(triCount)*8;
    at+=16; // morph target bounding sphere
    uint32_t hasVertices=u32(d+at);at+=4;
    uint32_t hasNormals=u32(d+at);at+=4;
    if(!hasVertices){error="DFF morph target has no vertex positions";return false;}
    if(!require(size_t(vertCount)*12)){error="Truncated DFF vertex positions";return false;}
    out.positions.resize(vertCount);
    for(uint32_t i=0;i<vertCount;i++){const uint8_t* v=d+at+i*12;out.positions[i]={f32(v),f32(v+4),f32(v+8)};}
    at+=size_t(vertCount)*12;
    if(hasNormals){
        if(!require(size_t(vertCount)*12)){error="Truncated DFF vertex normals";return false;}
        out.normals.resize(vertCount);
        for(uint32_t i=0;i<vertCount;i++){const uint8_t* n=d+at+i*12;out.normals[i]={f32(n),f32(n+4),f32(n+8)};}
    } else if(flags&GEOMETRY_NORMALS) { error="DFF normal flag set but morph target has no normals";return false; }
    for(const auto& t:out.triangles) if(t.a>=vertCount||t.b>=vertCount||t.c>=vertCount){error="DFF triangle index is out of range";return false;}
    return true;
}
void findGeometries(const uint8_t* d,const Chunk& parent,std::vector<Geometry>& out,std::string& error) {
    for(size_t p=parent.begin;p<parent.end;){
        Chunk c;if(!chunkAt(d,parent.end,p,c)){error="Invalid nested RenderWare chunk";return;}
        if(c.id==CHUNK_GEOMETRY){Geometry g;if(!parseGeometry(d,c,g,error))return;out.push_back(std::move(g));}
        else if(c.id==CHUNK_GEOMETRY_LIST||c.id==CHUNK_CLUMP) findGeometries(d,c,out,error);
        p=c.next;
    }
}
}
Model loadDff(const uint8_t* bytes,size_t size) {
    Model result;
    if(!bytes||size<12){result.error="DFF file is empty or truncated";return result;}
    Chunk root;if(!chunkAt(bytes,size,0,root)){result.error="Invalid RenderWare root chunk";return result;}
    if(root.id!=CHUNK_CLUMP){result.error="File root is not a RenderWare clump";return result;}
    findGeometries(bytes,root,result.geometries,result.error);
    if(result.error.empty()&&result.geometries.empty())result.error="Clump contains no supported geometry";
    return result;
}
}
