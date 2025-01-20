#include "beam.hpp"
#include <cassert>
int main() {
  Cells expected = {{0, 0}, {1, 0}, {2, 1}, {3, 1}};
  assert(beam(3, 1, 4) == expected);
  assert(beam(9, 3, 4) == expected);
  assert(beam(0, -1, 4).back() == std::make_pair(0, -3));
  assert(beam(-1, 1, 5).back() == std::make_pair(-4, 4));
  try {
    beam(0, 0, 1);
    assert(false);
  } catch (const std::invalid_argument &) {
  }
}
