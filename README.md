[![Test](https://github.com/RaidZeroLib/RaidZeroLib/actions/workflows/test.yml/badge.svg)](https://github.com/RaidZeroLib/RaidZeroLib/actions/workflows/test.yml)
[![Lint](https://github.com/RaidZeroLib/RaidZeroLib/actions/workflows/lint.yml/badge.svg)](https://github.com/RaidZeroLib/RaidZeroLib/actions/workflows/lint.yml)
[![Build](https://github.com/RaidZeroLib/RaidZeroLib/actions/workflows/build.yml/badge.svg)](https://github.com/RaidZeroLib/RaidZeroLib/actions/workflows/build.yml)
[![Docs](https://github.com/RaidZeroLib/RaidZeroLib/actions/workflows/docs.yml/badge.svg)](https://github.com/RaidZeroLib/RaidZeroLib/actions/workflows/docs.yml)
[![codecov](https://codecov.io/gh/RaidZeroLib/RaidZeroLib/graph/badge.svg)](https://codecov.io/gh/RaidZeroLib/RaidZeroLib)

# RaidZeroLib

## Demo

## Getting Started

## Features

## Installing

In a project made with `pixi v5 new`, add the package to the PROS environment:

```sh
pixi add -e pros raidzerolib-pros
```

Then, in `CMakeLists.txt`, find it with `find_package`, and add it to `LIBRARIES`:

```cmake
find_package(v5-cmake REQUIRED)
find_package(pros REQUIRED)
find_package(RaidZeroLib-pros REQUIRED)

v5_program(robot SOURCES src PLATFORM pros::kernel LIBRARIES RaidZeroLib-pros)
```

And include it in your code:

```cpp
#include "RaidZeroLib/pros.hpp"
```

## Credits
