#pragma once
#include "occupancy.hpp"
#include <istream>

namespace mapping {
struct Room {
  std::vector<std::string> rows;
  Cells poses;
  Bounds bounds() const { return {int(rows.at(0).size()), int(rows.size())}; }
  explicit Room(std::istream &input) {
    std::string row;
    while (std::getline(input, row)) {
      if (!row.empty() && row.back() == '\r')
        row.pop_back();
      if (row.empty() || row.size() > 1024 || rows.size() >= 1024 ||
          (!rows.empty() && rows[0].size() != row.size()))
        throw std::invalid_argument(
            "room must be rectangular, up to 1024 by 1024");
      for (int i = 0; i < int(row.size()); ++i) {
        if (row[i] == 'S') {
          poses.emplace_back(i, int(rows.size()));
          row[i] = '.';
        } else if (row[i] != '.' && row[i] != '#')
          throw std::invalid_argument("expected S . #");
      }
      rows.push_back(row);
    }
    if (rows.empty())
      throw std::invalid_argument("empty room");
  }
  Return probe(Cell origin, int dx, int dy) const {
    auto size = bounds();
    Ray ray(dx, dy, origin);
    Cell end{origin.first + dx, origin.second + dy};
    for (int i = 1;; ++i) {
      ray.step();
      if (!size.contains(ray.at))
        return {dx, dy, i, false};
      if (rows[ray.at.second][ray.at.first] == '#')
        return {dx, dy, i, true};
      if (ray.at == end)
        return {dx, dy, i, false};
    }
  }
  void scan(int radius, std::ostream &out) const {
    if (radius < 1 || radius > 512)
      throw std::invalid_argument("radius must be 1..512");
    if (poses.empty())
      throw std::invalid_argument("add at least one sensor pose S");
    out << "size " << bounds().width << ' ' << bounds().height << '\n';
    for (auto at : poses) {
      out << "pose " << at.first << ' ' << at.second << '\n';
      auto emit = [&](int dx, int dy) {
        auto r = probe(at, dx, dy);
        out << (r.hit ? "hit " : "clear ") << dx << ' ' << dy << ' ' << r.steps
            << '\n';
      };
      // Each perimeter cell appears once, including all four corners.
      for (int j = -radius; j < radius; ++j) {
        emit(radius, j);
        emit(-j, radius);
        emit(-radius, -j);
        emit(j, -radius);
      }
    }
  }
  void compare(const Map &map, std::ostream &out) const {
    if (map.size.width != bounds().width || map.size.height != bounds().height)
      throw std::invalid_argument("recording dimensions differ from room");
    int free = 0, wall = 0, unknown = 0, false_hit = 0, miss = 0;
    for (int y = 0; y < map.size.height; ++y)
      for (int x = 0; x < map.size.width; ++x) {
        char truth = rows[y][x], guess = map.tile({x, y});
        if (guess == '?')
          ++unknown;
        else if (guess == '.')
          truth == '.' ? ++free : ++miss;
        else
          truth == '#' ? ++wall : ++false_hit;
      }
    out << "free " << free << "  walls " << wall << "  unknown " << unknown
        << "  false walls " << false_hit << "  missed walls " << miss << '\n';
  }
};
} // namespace mapping
