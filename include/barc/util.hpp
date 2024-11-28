#pragma once

#include <cmath>
#include <vector>

namespace barc {
  float avg(std::vector<float> values);
  constexpr float degToRad(float deg) { return deg * M_PI / 180; }
  constexpr float radToDeg(float rad) { return rad * 180 / M_PI; }
};