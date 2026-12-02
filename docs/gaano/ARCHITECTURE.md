# Nonplanar architecture at the audited commit

Commit: [`6b565e20d5d3edd76d657907d56d4903fb0d9c0f`](https://github.com/NaderM2/GAANO/commit/6b565e20d5d3edd76d657907d56d4903fb0d9c0f).

```text
mesh/config -> PrintObject::slice -> mode/field selection
            -> PrintObject nonplanar dispatch
            -> nested planar paths or native field contours
            -> 3D road lift + bead/axis assignment
            -> ordering and head checks -> conformal patches
            -> GCode conformal emission -> post-export clearance verification
```

The selection is visible in [`PrintObjectSlice.cpp:1571-1601`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/PrintObjectSlice.cpp#L1571-L1601); dispatch and patch construction are in [`PrintObject.cpp:828-920`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/PrintObject.cpp#L828-L920). `ConformalPatch::shell_paths` is populated by the field route in [`OrientationField.cpp:2596-2617`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/Nonplanar/OrientationField.cpp#L2596-L2617).

The fixed-head deform route is selected for SmoothMorph, a field file, or configured deformation in `deform_slice_requested` ([`DeformSlice.cpp:887-916`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/Nonplanar/DeformSlice.cpp#L887-L916)). The field-file route explicitly requires the first three layers to remain planar in [`build_deform_slice`, lines 2145-2156](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/Nonplanar/DeformSlice.cpp#L2145-L2156).

The native route obtains a `LayerField` from conformal, one-shot, or file input in [`native_field`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/Nonplanar/NativePrint.cpp#L150-L169), extracts field contours in [`NativeLayers.cpp:203-231`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/Nonplanar/NativeLayers.cpp#L203-L231), lifts nested planar paths in [`NativePrint.cpp:1062-1083`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/Nonplanar/NativePrint.cpp#L1062-L1083), then orders them in [`NativePrint.cpp:1223-1233`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/Nonplanar/NativePrint.cpp#L1223-L1233).

The rotary field route builds `OrientationField`, maps a nested print back through its inverse chart, and iterates order/tilt relaxation in [`OrientationField.cpp:2014-2040`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/Nonplanar/OrientationField.cpp#L2014-L2040), [`OrientationField.cpp:2121-2182`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/Nonplanar/OrientationField.cpp#L2121-L2182), and [`OrientationField.cpp:2512-2587`](https://github.com/NaderM2/GAANO/blob/6b565e20d5d3edd76d657907d56d4903fb0d9c0f/engine/src/libslic3r/Nonplanar/OrientationField.cpp#L2512-L2587). This is not the first integration target for standard three-axis printers.
