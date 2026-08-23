# PSP Porting Plan

This plan focuses on recreating a PSP-native game using original code and authorized data.

## Legal and content boundaries

- Keep decompiled Unity/C# code out of this repository.
- Keep commercial assets out of this repository unless you own redistribution rights.
- Prefer replacement assets, placeholder art, or runtime loading of user-supplied data.
- Avoid using protected names or logos in distributable builds unless permission is granted.

## Technical constraints

The PSP has limited CPU, RAM, VRAM, storage bandwidth, and shader support compared with the original Unity target. Design every system around those limits.

| Area | PSP-oriented approach |
| --- | --- |
| Rendering | Use fixed-function GU-style rendering, texture atlases, low-poly meshes, and baked lighting. |
| Audio | Stream compressed music carefully and keep short SFX resident when possible. |
| Game logic | Use deterministic C/C++ systems instead of porting managed Unity runtime behavior. |
| Levels | Convert scenes into lightweight sector/room data with explicit triggers. |
| UI | Use bitmap fonts and simple sprite batches. |

## Milestones

1. **Boot shell:** create a PSP executable with a stable main loop.
2. **Input layer:** map PSP buttons and analog stick to game actions.
3. **Asset loader:** define original formats for textures, sounds, rooms, and scripts.
4. **Scene prototype:** render a small test room with collision and camera movement.
5. **Interaction system:** implement doors, pickups, switches, and scripted events.
6. **Optimization pass:** profile memory, draw calls, texture swaps, and load times.
7. **Packaging:** produce EBOOT/PBP builds with documentation for user-owned data.

## dnSpy reference workflow

If you inspect managed assemblies with dnSpy, treat them only as private reference material that helps you write high-level notes. Do not paste method bodies, class layouts, identifiers, or serialized proprietary data into this repository. Recreate systems from your own descriptions and test cases.
