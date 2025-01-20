# Grid beam traversal

Start a ray at the center of the origin tile. Which cells should a simulated range sensor inspect?

```cpp
#include "beam.hpp"
auto cells = beam(3, 1, 4);
// (0,0), (1,0), (2,1), (3,1)
```

Direction components are signed integers. At a corner the ray enters the diagonal cell directly. Tiles touched only at a single point are excluded. The code compares crossing times by cross multiplication and accepts up to a million visited cells with direction components up to a million.

`g++ -std=c++17 -Wall -Wextra -pedantic test.cpp -o check && ./check`
