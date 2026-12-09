#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace rw {
struct Vec2 { float x=0, y=0; };
struct Vec3 { float x=0, y=0, z=0; };
struct Triangle { uint32_t a=0,b=0,c=0, material=0; };
struct Geometry {
    std::vector<Vec3> positions;
    std::vector<Vec3> normals;
    std::vector<Vec2> uv0;
    std::vector<Triangle> triangles;
    uint32_t materialCount=0;
};
struct Model {
    std::vector<Geometry> geometries;
    std::string error;
    bool ok() const { return error.empty() && !geometries.empty(); }
};
// Reads the non-native RenderWare geometry stream used by classic PC DFF files.
// Native/platform-specific geometry is rejected explicitly instead of being misread.
Model loadDff(const uint8_t* bytes, size_t size);
}
