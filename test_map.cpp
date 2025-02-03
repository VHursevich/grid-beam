#include "occupancy.hpp"
#include <cassert>
#include <random>
using namespace mapping;

// A slab intersection oracle enumerates a bounding rectangle instead of
// walking its grid. A single contact point has no positive-length interval.
Cells reference(int x, int y) {
  std::vector<std::pair<double, Cell>> crossed;
  for (int u = std::min(x, 0); u <= std::max(x, 0); ++u)
    for (int v = std::min(y, 0); v <= std::max(y, 0); ++v) {
      double begin = 0, end = 1;
      auto clip = [&](int dir, int cell) {
        if (!dir)
          return;
        auto a = (cell - .5) / dir, b = (cell + .5) / dir;
        begin = std::max(begin, std::min(a, b));
        end = std::min(end, std::max(a, b));
      };
      clip(x, u);
      clip(y, v);
      if (end > begin)
        crossed.push_back({begin, {u, v}});
    }
  std::sort(crossed.begin(), crossed.end());
  Cells cells;
  for (auto p : crossed)
    cells.push_back(p.second);
  return cells;
}

int main() {
  std::mt19937 rng(558);
  for (int trial = 0; trial < 2000; ++trial) {
    int dx = int(rng() % 51) - 25, dy = int(rng() % 51) - 25;
    if (!dx && !dy)
      dx = 1;
    auto cells = reference(dx, dy);
    assert(beam(dx, dy, int(cells.size())) == cells);
  }
  Map m({5, 3});
  m.begin({1, 1});
  for (int i = 0; i < 100; ++i)
    m.record({1, 0, 2, true});
  m.record({1, 0, 10, false});
  m.record({-1, 0, 2, true});
  m.finish();
  assert(m.score({3, 1}) == 4);
  assert(m.score({2, 1}) == -2);
  assert(m.score({4, 1}) == -2 && m.score({0, 1}) == -2);
  for (int i = 0; i < 2; ++i) {
    m.begin({1, 1});
    m.record({1, 0, 3, false});
    m.finish();
  }
  assert(m.tile({3, 1}) == '?');
  for (int i = 0; i < 100; ++i) {
    m.begin({1, 1});
    m.record({1, 0, 2, true});
    m.finish();
  }
  assert(m.score({1, 1}) == -12 && m.score({3, 1}) == 12);
}
