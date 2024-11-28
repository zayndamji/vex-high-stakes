#include "barc/util.hpp"

using namespace barc;

float avg(std::vector<float> values) {
  float sum = 0;
  for (float value : values) { sum += value; }
  return sum / values.size();
}