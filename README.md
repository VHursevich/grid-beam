# Blind corners in a workshop

Six range sensors scan a 43 × 15 floor. How much can they see around the shelving? The reconstruction below comes from `make demo`. Periods are free space, hashes are obstacles and question marks indicate cells without a net observation.

```text
???????##################?????#########????
????????........#........#???..........????
????????#.......#........#.?..?#......#????
#...???##.......#........#....##......##..#
#........................#................#
#...???##................#................#
?????####.......#........#................#
?????...........#...........?##......##...#
?####..##########...........?.....#...???.#
#...............#........#........#..#?????
#...............######...##########..######
#.........#?#.............................#
#.........#?#.............................#
#.........................................#
#############?#?###########################
```

Of 645 cells, **76 remain unknown**. Try moving a sensor marker `S` in [workshop.txt](workshop.txt) into the upper left corner. Re-run the commands and check whether the new view costs coverage elsewhere.

```sh
make
./grid-beam scan 15 < workshop.txt > sweeps.txt
./grid-beam ascii < sweeps.txt
./grid-beam score workshop.txt < sweeps.txt
./grid-beam pgm < sweeps.txt > occupancy.pgm
```

The simulator casts one ray toward each perimeter cell of a square of radius 15. A ray stops on hitting a wall, leaving the floor or reaching its limit. The mapper sees only the returned records. The scorer loads the reference separately and counts correct free and occupied classifications, unknowns, false walls and missed walls. The binary PGM uses dark pixels for occupied cells and gray 128 for an even split.

### Read a sweep log

```text
size 8 4
pose 1 1
hit 3 1 3
clear 0 -1 4
```

Grid coordinates are zero-based, with x increasing right and y increasing down. Each `pose x y` begins a new sweep. The fields after `hit` or `clear` are integer direction components and a count of **grid transitions**, excluding the starting cell. In this example the first ray passes through (2,1) and (3,2) and hits (4,2). A clear ray has no obstacle at its endpoint. The second ray exits the map and its remaining steps are ignored.

- The ray starts at the center of the sensor cell. Crossing an exact corner visits the diagonal cell directly. A corner grazed at a single point contributes no evidence.
- A sweep adds +1 log-odds for each hit cell and −0.5 for each free cell, including the sensor cell. Multiple observations count once per cell per sweep, with hits taking priority. Scores start at zero and saturate at ±3.
- Use dimensions up to 1024 × 1024, a simulation radius of 1–512 cells and up to a million transitions per input ray. Clipping a distant hit does not create an artificial map border.

This is a discrete sensor experiment. It assumes known poses, no motion during a sweep and a static world. The update strengths are illustrative. Real sensors need a calibrated inverse sensor model.

### Embed just the traversal

```cpp
#include "beam.hpp"
auto cells = beam(3, 1, 4);
// (0,0), (1,0), (2,1), (3,1)
```

Here the count **includes** the origin. [The iterator](beam.hpp) compares crossing times with integer arithmetic. Run `make test` with C++17 and Python 3 to compare 2,000 rays with a separate rectangle-intersection oracle, replay 60 generated rooms, check repeated hits and validate the raw PGM.
