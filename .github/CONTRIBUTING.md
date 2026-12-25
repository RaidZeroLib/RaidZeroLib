# Contributing

Work happens on branches merged into `main` through pull requests, one change per pull request.

## Environment

Install [pixi](https://pixi.sh) and the [Pixi V5 CLI](https://github.com/RaidZeroLib/cli). `pixi.toml`
defines the host and PROS environments, including the compiler and ccache. `pixi run` sets up the selected
environment on first use.

## Commands

```sh
pixi run test     # builds and runs the tests, with address and undefined-behavior sanitizers: the quick loop
pixi run lint     # fails if anything is not formatted
pixi run coverage # runs the tests, then reports which lines they ran
pixi run format   # formats the library and tests
pixi run docs     # builds the documentation into website/
```

The repository is also a robot project: `src/main.cpp` is an example program using the library in
`src/RaidZeroLib/` and `include/RaidZeroLib/`. Build and upload the example with:

```sh
pixi v5 build example
pixi v5 upload example
```

Tests are in `test/RaidZeroLib/`, mirroring `src/RaidZeroLib/`. Every warning is an error, in the V5 and test builds.
Host tests and coverage use `build/host/`; the example's ELF and BIN are in `build/pros/programs/`.
The build driver merges compilation databases into `build/compile_commands.json` for clangd.

## Releasing

`recipe/` packages the library as `raidzerolib`, the API and the simulation from `cmake/RaidZeroLib.cmake`, and
`raidzerolib-pros`, the PROS hardware and runtime from `cmake/RaidZeroLib-pros.cmake`. CMake knows them as
`RaidZeroLib` and `RaidZeroLib-pros`. To release, set the version in `recipe/recipe.yaml` and merge it. The
[registry](https://github.com/RaidZeroLib/registry) publishes each new version to the channel, and CI tags it and
makes a GitHub release.
