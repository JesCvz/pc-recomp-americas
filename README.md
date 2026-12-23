# PC Recomp Scaffold

A target-neutral C++20 foundation for experimenting with native PC recompilation. The project separates runtime orchestration from rendering so a native graphics backend can be added without tying the runtime to console-oriented compatibility behavior.

This repository currently contains infrastructure only. It does not identify or support a specific game.

## Status

Implemented:

- A small runtime that dispatches sequential frames.
- An injectable `recomp::Renderer` interface.
- An explicit null renderer with no graphics output.
- A native executable and dependency-free smoke tests.

Not implemented:

- A recompiler, loader, generated program, or guest CPU/memory model.
- A window system or hardware graphics backend.
- Shader authoring, material conversion, or asset processing.
- Game-specific code, data, assets, or compatibility claims.

The application runs one no-op frame and exits. The null renderer is deliberately not a mock hardware renderer.

## Design direction

Future native backends should expose PC hardware capabilities directly rather than reproduce a console presentation by default. Graphics API, windowing, device ownership, shader pipeline, resource lifetime, resize behavior, and error policy will be chosen when the first backend is designed.

Recompiled code should be integrated as a separate, explicit component. Missing generated code must never be represented as successful execution.

## Requirements

- CMake 3.20 or newer.
- A C++20 compiler.
- Windows with Visual Studio 2022 for the commands below.

## Build and test

From a Visual Studio 2022 developer command prompt:

```bat
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
.\build\Debug\recomp_app.exe
```

Expected application output:

```text
pc-recomp scaffold
renderer: null (no graphics output)
recompiled module: not integrated
```

## Project layout

```text
include/recomp/    Public runtime and renderer interfaces
src/               Runtime implementation and executable entry point
tests/             Dependency-free smoke tests
```

## Extending the runtime

Implement `recomp::Renderer` in a separate backend target and inject it into `recomp::Runtime`. Keep backend-specific types out of the runtime interface unless a concrete requirement justifies them.

Add real generated sources only with documented inputs, provenance, and integration behavior. Do not commit copyrighted game content or confidential source material.

## Reference material

The scaffold does not depend on external SDKs or reference bundles. Keep proprietary SDKs, restricted documentation, game assets, and confidential source material out of version control. Future target-specific design decisions should be based on legally usable material rather than inferred behavior.
