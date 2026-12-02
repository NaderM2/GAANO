# GAANO Phase 2: upstream source audit

Audited repository: `NaderM2/GAANO`, branch `feature/gaano-core`, commit [`6b565e20d5d3edd76d657907d56d4903fb0d9c0f`](https://github.com/NaderM2/GAANO/commit/6b565e20d5d3edd76d657907d56d4903fb0d9c0f) (2026-12-02 audit). All line references below are pinned to that commit. This is a source inspection, not a successful build or performance measurement. No slicing algorithms were changed in Phase 2.

## Confirmed execution path

1. `PrintObject::slice` prepares normal region slices, can replace them with a native override, then selects multiplanar, native field, or orientation field in [`PrintObjectSlice.cpp:1561-1601`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/PrintObjectSlice.cpp#L1561-L1601).
2. `PrintObject` dispatches native, rotary field, multiplanar, deform, or curved shell work in [`PrintObject.cpp:828-920`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/PrintObject.cpp#L828-L920). These branches are alternatives, so no single path should be described as the universal nonplanar pipeline.
3. Native field slicing loads a conformal, one-shot, or file field in [`NativePrint.cpp:150-169`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/Nonplanar/NativePrint.cpp#L150-L169). `build_native_patch` creates planar paths in a nested print, lifts them into 3D, and assigns bead geometry and tool axes in [`NativePrint.cpp:899-926`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/Nonplanar/NativePrint.cpp#L899-L926) and [`NativePrint.cpp:1062-1142`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/Nonplanar/NativePrint.cpp#L1062-L1142).
4. Fixed-head deformation creates a nested planar configuration, maps paths to a layer field, and installs resulting patches in [`DeformSlice.cpp:151-206`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/Nonplanar/DeformSlice.cpp#L151-L206), [`DeformSlice.cpp:1360-1399`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/Nonplanar/DeformSlice.cpp#L1360-L1399), and [`DeformSlice.cpp:2128-2158`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/Nonplanar/DeformSlice.cpp#L2128-L2158).
5. `emit_conformal_extrusion` conditions segments, calculates deposited volume and speed caps, and writes the resulting moves in [`ConformalEmit.cpp:290-425`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/GCode/ConformalEmit.cpp#L290-L425) and [`ConformalEmit.cpp:450-565`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/GCode/ConformalEmit.cpp#L450-L565).

## Audit outcome

Upstream already computes gradients, chooses some gradient-informed layer directions, compensates bead geometry, limits Z feedrate, and checks head clearance. The confirmed opportunity is a *candidate selection* layer for fixed-head paths that uses the existing field and validation machinery. There is no evidence yet that any new optimizer will improve print time or surface quality. See [ALGORITHM_INVENTORY.md](ALGORITHM_INVENTORY.md), [GAP_ANALYSIS.md](GAP_ANALYSIS.md), and [BENCHMARK_PLAN.md](BENCHMARK_PLAN.md).

## Phase 3-5 status at this audit

The audited commit has no workflow runs returned by the public Actions commit query and no statuses returned by the connected GitHub check. Visual Studio 2022 Community includes CMake 3.31.6, Ninja 1.12.1 and MSVC 14.44 outside PATH. A complete source checkout and the engine's dependency bundle are not yet available locally, so no configure/build or measured benchmark has passed. Phase 4 gradient extraction and Phase 5 candidate path generation must start by reusing the existing APIs described in [INTEGRATION_POINTS.md](INTEGRATION_POINTS.md); new behavior remains unverified until a build and comparison can run.

## License

The root [`LICENSE`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/LICENSE#L1-L12) and [`engine/LICENSE.txt`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/LICENSE.txt#L1-L12) are AGPL-3.0. Preserve these notices and license obligations in subsequent source changes and distributions.
