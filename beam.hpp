#pragma once
#include <cstdlib>
#include <stdexcept>
#include <utility>
#include <vector>
using Cells = std::vector<std::pair<int, int>>;
inline Cells beam(int dx, int dy, int count) {
  if ((dx == 0 && dy == 0) || std::abs((long long)dx) > 1000000 ||
      std::abs((long long)dy) > 1000000 || count < 0 || count > 1000000)
    throw std::invalid_argument("bad ray");
  int x = 0, y = 0;
  int sx = (dx > 0) - (dx < 0), sy = (dy > 0) - (dy < 0);
  long long tx = std::abs(dy), ty = std::abs(dx);
  Cells out;
  while (count--) {
    out.emplace_back(x, y);
    bool horizontal = tx <= ty, vertical = ty <= tx;
    if (horizontal) {
      x += sx;
      tx += 2 * std::abs(dy);
    }
    if (vertical) {
      y += sy;
      ty += 2 * std::abs(dx);
    }
  }
  return out;
}
