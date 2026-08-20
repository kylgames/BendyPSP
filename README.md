# BendyPSP

Clean-room PSP homebrew scaffold for building a legally owned/authorized 2D/3D horror game inspired by an existing Unity title.

> **Important:** Do not commit or distribute decompiled source, proprietary assets, trademarks, audio, textures, models, or scripts from commercial games unless you have explicit permission from the rights holder. Use this repository for original code and for adapters that load user-provided, legally obtained data.

## Goals

- Provide a small PSP SDK application that boots on real hardware or PPSSPP.
- Establish a portable game-loop structure: initialize, update, render, shutdown.
- Keep game systems independent from proprietary Unity/dnSpy output.
- Document a safe workflow for reimplementing behavior from legally reviewed design notes.

## Non-goals

- No copyrighted game code or assets are included.
- No Unity decompiled C# should be copied into this repository.
- No reverse-engineered DRM, bypasses, or redistributed commercial content.

## Prerequisites

Install a PSP homebrew toolchain such as [pspdev](https://github.com/pspdev/pspdev), then ensure the SDK tools are available on your `PATH`:

```sh
psp-gcc --version
cmake --version
make --version
```

## Build

```sh
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=$PSPDEV/psp/share/pspdev.cmake
cmake --build build
```

The resulting EBOOT/PBP output can be copied to a PSP memory stick or opened with PPSSPP.


## Using dnSpy safely

If dnSpy opens framework assemblies like `System.Core.dll`, switch to `Assembly-CSharp` to inspect game-specific types. Keep that inspection outside this repository and write only clean-room behavior notes. See `docs/dnspy-clean-room-guide.md` for a step-by-step workflow.

## Clean-room porting workflow

1. Write high-level behavior notes from gameplay observation or authorized design documentation.
2. Create original C/C++ implementations for PSP systems in `src/`.
3. Store only original or licensed replacement assets under an `assets/` directory.
4. Keep any private extraction/decompilation experiments outside this repository.
5. Track compatibility and performance constraints in `docs/porting-plan.md`.
6. Put original behavior summaries in `docs/reimplementation-notes/` before writing PSP code.

## Repository layout

```text
.
├── CMakeLists.txt
├── README.md
├── docs/
│   └── porting-plan.md
└── src/
    └── main.c
```
