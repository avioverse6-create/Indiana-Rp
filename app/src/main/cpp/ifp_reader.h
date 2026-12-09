#pragma once
#include "skeletal_animation.h"
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace anim {
struct Package { std::string name; std::vector<Clip> clips; std::string error; };
Package loadAnp3(const uint8_t* data,size_t size);
}
