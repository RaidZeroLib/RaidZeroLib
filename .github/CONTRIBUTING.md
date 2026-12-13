# Contributing

Work happens on branches merged into `main` through pull requests, one change per pull request.

## Environment

Install [pixi](https://pixi.sh). `pixi.toml` pins every tool, including the V5 toolchain and PROS through
`rz-pros`, and defines the commands below; `pixi run` sets up the environment on first use.

## Commands

```sh
pixi run test     # host build and tests, with address and undefined-behavior sanitizers: the quick loop
pixi run lint     # fails if anything is not formatted
pixi run coverage # runs the tests, then reports which lines they ran
pixi run format   # formats the library and tests
pixi run docs     # builds the documentation into website/
```

The repository is also a robot project: `src/main.cpp` is an example program using the library in
`src/RaidZeroLib/` and `include/RaidZeroLib/`. `rz build` and `rz upload` work as in any project; without rz-cli:

```sh
pixi run cmake -S . -B build && pixi run cmake --build build
```

Every warning is an error, on the host and V5 builds.
