#include "simulator.hpp"
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>

using namespace mapping;
template <class... Values> void parse(std::istream &line, Values &...args) {
  std::string extra;
  if (!(line >> ... >> args) || line >> extra)
    throw std::invalid_argument("bad arguments");
}

Map reconstruct(std::istream &input) {
  std::optional<Map> map;
  int poses = 0, row = 0, rays = 0;
  std::string line;
  while (std::getline(input, line)) {
    ++row;
    std::istringstream parser(line);
    std::string kind;
    if (!(parser >> kind))
      continue;
    try {
      if (!map && kind == "size") {
        int w, h;
        parse(parser, w, h);
        map.emplace(Bounds{w, h});
      } else if (map && kind == "pose") {
        Cell p;
        parse(parser, p.first, p.second);
        if (poses) {
          if (!rays)
            throw std::invalid_argument("sweep has no rays");
          map->finish();
        }
        map->begin(p);
        ++poses;
        rays = 0;
      } else if (map && (kind == "hit" || kind == "clear")) {
        Return r{};
        parse(parser, r.dx, r.dy, r.steps);
        r.hit = kind == "hit";
        map->record(r);
        ++rays;
      } else
        throw std::invalid_argument("unexpected directive");
    } catch (const std::invalid_argument &err) {
      throw std::invalid_argument("line " + std::to_string(row) + ": " +
                                  err.what());
    }
  }
  if (!poses || !rays)
    throw std::invalid_argument("expected a complete sweep");
  map->finish();
  return std::move(*map);
}
int main(int argc, char **argv) {
  try {
    std::string cmd = argc > 1 ? argv[1] : "";
    if (cmd == "scan" && argc == 3) {
      std::istringstream arg(argv[2]);
      int radius;
      parse(arg, radius);
      Room(std::cin).scan(radius, std::cout);
    } else if (cmd == "score" && argc == 3) {
      std::ifstream input(argv[2]);
      if (!input)
        throw std::invalid_argument("cannot read reference room");
      Room(input).compare(reconstruct(std::cin), std::cout);
    } else if ((cmd == "ascii" || cmd == "pgm") && argc == 2) {
      reconstruct(std::cin).draw(std::cout, cmd == "pgm");
    } else
      throw std::invalid_argument(
          "grid-beam scan RADIUS | score ROOM | ascii | pgm");
    return std::cout ? 0 : 1;
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 2;
  }
}
