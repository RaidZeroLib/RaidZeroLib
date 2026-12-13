# Contributing

Work happens on branches merged into `main` through pull requests, one change per pull request.

## Environment

Install [pixi](https://pixi.sh). `pixi.toml` pins every tool, including the V5 toolchain and PROS through
`rz-pros`, and defines the commands below; `pixi run` sets up the environment on first use.

## Commands

```sh
pixi run test     # builds and runs the tests, with address and undefined-behavior sanitizers: the quick loop
pixi run lint     # fails if anything is not formatted
pixi run coverage # runs the tests, then reports which lines they ran
pixi run format   # formats the library and tests
pixi run docs     # builds the documentation into website/
```

The repository is also a robot project: `src/main.cpp` is an example program using the library in
`src/RaidZeroLib/` and `include/RaidZeroLib/`. `rz build` and `rz upload` work as in any project; without rz-cli:

```sh
pixi run build
```

Tests are in `test/RaidZeroLib/`, mirroring `src/RaidZeroLib/`. Every warning is an error, in the V5 and test builds.

## Releasing

`recipe/` packages the library as `raidzerolib`, the API and the simulation from `cmake/RaidZeroLib.cmake`, and
`raidzerolib-pros`, the PROS hardware and runtime from `cmake/RaidZeroLib-pros.cmake`. CMake knows them as
`RaidZeroLib` and `RaidZeroLib-pros`. To release, set the version in `recipe/recipe.yaml` and merge it. The
[registry](https://github.com/RaidZeroLib/registry) publishes each new version to the channel, and CI tags it and
makes a GitHub release.
