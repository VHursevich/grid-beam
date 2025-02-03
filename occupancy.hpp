#pragma once
#include "beam.hpp"
#include <algorithm>
#include <cmath>
#include <ostream>
#include <string>

namespace mapping {
struct Bounds {
  int width, height;
  Bounds(int w, int h) : width(w), height(h) {
    if (w <= 0 || h <= 0 || w > 1024 || h > 1024)
      throw std::invalid_argument("expected grid dimensions from 1 to 1024");
  }
  bool contains(Cell p) const {
    return p.first >= 0 && p.first < width && p.second >= 0 &&
           p.second < height;
  }
  int index(Cell p) const {
    if (!contains(p))
      throw std::out_of_range("cell outside map");
    return p.second * width + p.first;
  }
};

struct Return {
  int dx, dy, steps;
  bool hit;
};

class Map {
  // Evidential units are quarter log-odds. Commit only touched cells so a
  // scan of a tiny room is independent of the total floor-plan area.
  std::vector<int> sums, marks, touched;
  Cell origin;
  bool active = false;
  void mark(Cell cell, int value) {
    int i = size.index(cell);
    if (!marks[i]) {
      touched.push_back(i);
      marks[i] = value;
    } else {
      marks[i] = std::max(marks[i], value);
    }
  }

public:
  Bounds size;
  explicit Map(Bounds bounds)
      : sums(bounds.width * bounds.height), marks(sums.size()), size(bounds) {}
  void begin(Cell pose) {
    if (active)
      throw std::logic_error("finish current sweep first");
    if (!size.contains(pose))
      throw std::invalid_argument("pose outside map");
    origin = pose;
    active = true;
    mark(pose, -2);
  }
  void record(Return r) {
    if (!active)
      throw std::invalid_argument("expected a pose before any rays");
    if (r.steps < 1 || r.steps > 1000000)
      throw std::invalid_argument("invalid crossing count");
    Ray ray(r.dx, r.dy, origin);
    for (int k = 1; k <= r.steps; ++k) {
      ray.step();
      // Clipping a distant hit must never create a wall at the map edge.
      if (!size.contains(ray.at))
        break;
      mark(ray.at, k == r.steps && r.hit ? 4 : -2);
    }
  }
  void finish() {
    if (!active)
      throw std::logic_error("no active sweep");
    for (int i : touched) {
      sums[i] = std::clamp(sums[i] + marks[i], -12, 12);
      marks[i] = 0;
    }
    touched.clear();
    active = false;
  }
  int score(Cell p) const { return sums[size.index(p)]; }
  char tile(Cell p) const {
    int n = score(p);
    return n < 0 ? '.' : n > 0 ? '#' : '?';
  }
  void draw(std::ostream &out, bool image = false) const {
    if (image)
      out << "P5\n" << size.width << ' ' << size.height << "\n255\n";
    for (int y = 0; y < size.height; ++y) {
      for (int x = 0; x < size.width; ++x) {
        if (image) {
          auto intensity =
              std::lround(255 / (1 + std::exp(score({x, y}) * .25)));
          out.put(static_cast<char>(intensity));
        } else
          out << tile({x, y});
      }
      if (!image)
        out << '\n';
    }
  }
};
} // namespace mapping
