#pragma once
#include <cstdlib>
#include <stdexcept>
#include <utility>
#include <vector>

using Cell = std::pair<int, int>;
using Cells = std::vector<Cell>;

// Twice the time to the next half-cell crossing, scaled by |dx * dy|.
// Axis-aligned rays work as well: the changing coordinate has zero crossing
// key.
class Ray {
  int sx, sy, ax, ay;
  long long tx, ty;

public:
  Cell at;
  Ray(int dx, int dy, Cell origin = {0, 0}) : at(origin) {
    if ((!dx && !dy) || std::abs((long long)dx) > 1000000 ||
        std::abs((long long)dy) > 1000000)
      throw std::invalid_argument("bad ray direction");
    sx = (dx > 0) - (dx < 0);
    sy = (dy > 0) - (dy < 0);
    ax = std::abs(dx);
    ay = std::abs(dy);
    tx = ay;
    ty = ax;
  }
  void step() {
    bool horizontal = tx <= ty, vertical = ty <= tx;
    if (horizontal) {
      at.first += sx;
      tx += 2 * ay;
    }
    if (vertical) {
      at.second += sy;
      ty += 2 * ax;
    }
  }
};

inline Cells beam(int dx, int dy, int count) {
  if (count < 0 || count > 1000000)
    throw std::invalid_argument("bad cell count");
  Ray ray(dx, dy);
  Cells out;
  out.reserve(count);
  while (count--) {
    out.push_back(ray.at);
    ray.step();
  }
  return out;
}
