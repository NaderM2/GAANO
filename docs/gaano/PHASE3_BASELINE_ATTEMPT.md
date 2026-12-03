# Phase 3 baseline attempt

Status: **incomplete**. This is an environment and configuration record, not a slicing benchmark. No engine binary, smoke slice, existing test result, or performance measurement has been produced.

## Source and host

- Feature source archive: [`cefceca6085dd8a00d0aa1fae1209f41e9c0f3a5`](https://github.com/NaderM2/GAANO/commit/cefceca6085dd8a00d0aa1fae1209f41e9c0f3a5), SHA-256 `76D68BD329C3B29FA4D1BB6B2028B9DBDD4AAA1056D961AA8D654E81FB55C352`. Archive extraction succeeded; the tree contains 20,672 non-hidden files.
- Unmodified audit-baseline archive: [`6b565e20d5d3edd76d657907d56d4903fb0d9c0f`](https://github.com/NaderM2/GAANO/commit/6b565e20d5d3edd76d657907d56d4903fb0d9c0f), SHA-256 `3246B7F7EBE8617885430E31C53932743B42554432EBBFCC0A5F2FA314196949`. The archive downloaded and listed correctly but has not been built.
- Host: Windows 10.0.26300.9818, MSVC 19.44.35222, CMake 3.31.6-msvc6, Ninja 1.12.1. C: had about 8.45 GB free before the dependency attempt.

## Actual configuration results

1. Ninja engine configuration from a short build directory failed in CMake's compiler test: MSVC reported `fatal error C1902: Program database manager mismatch`. The compiler accepts the standalone GAANO selector with `/W4 /WX`; that does not validate the full engine.
2. Visual Studio 2022 generator engine configuration reached the project dependency checks and stopped at `find_package(Boost 1.83.0)`: neither `BoostConfig.cmake` nor `boost-config.cmake` was available. The attempted options were `SLIC3R_GUI=OFF`, `SLIC3R_CAD=OFF`, `SLIC3R_BUILD_SLICE_TOOL=ON`, and `BUILD_TESTS=OFF`.
3. The repository's `engine/deps` superbuild configured with the Visual Studio 2022 generator and `DEPS_ARCH=x64`, `SLIC3R_CAD=OFF`. Its generated install prefix is `OrcaSlicer_dep/usr/local`. The source tree includes the [Windows dependency recipe](https://github.com/NaderM2/GAANO/blob/cefceca6085dd8a00d0aa1fae1209f41e9c0f3a5/.github/scripts/build/deps-win.sh) and [dependency target list](https://github.com/NaderM2/GAANO/blob/cefceca6085dd8a00d0aa1fae1209f41e9c0f3a5/.github/scripts/build/deps-targets.txt).
4. A fresh Ninja dependency configuration succeeded. Its first Boost build initially reproduced C1902 in Boost's nested CMake compiler test. Setting the MSVC `_CL_=/Z7` environment override made that test pass. Boost 1.84.0 downloaded and its SHA-256 matched the value declared by the dependency recipe. The Visual Studio generator build remained at `Checking Build System`; the Ninja retry reached later Boost checks but produced no further progress. Both attempts were stopped without a completed dependency install. These are host build observations, not an upstream code failure.
5. WSL did not provide a Linux fallback: `wsl.exe --list --quiet` returned `Wsl/E_ACCESSDENIED`.

## Gate

Phase 3 requires a dependency install, an unmodified-baseline engine build, executable smoke slice, and logged existing checks on the supported host. None has passed. Phases 4 and 5 code remains experimental until this gate and the [benchmark plan](BENCHMARK_PLAN.md) are run.
