# BendyPSP

Homebrew PSP prototype inspired by first-person ink-horror level design, implemented from scratch with original code and placeholder flat-color geometry.

## Current milestone

- PSP GU/GUM renderer, without a third-party engine.
- Square 3D test room with floor, ceiling, and four walls.
- First-person camera:
  - Analog stick moves forward/backward and strafes relative to view yaw.
  - D-pad left/right rotates yaw.
  - D-pad up/down adjusts pitch with clamp.
  - Simple camera bounds keep the view away from walls to avoid PSP near-plane artifacts.
- Modular source layout for growing into levels, inventory, enemies, and AI.

## Build

```sh
make
```

The pspdev toolchain must be installed and available in `PATH`. A successful build generates `EBOOT.PBP`, which can be opened in PPSSPP.

## Controls

| Input | Action |
| --- | --- |
| Analog stick | Move / strafe |
| D-pad left/right | Turn camera yaw |
| D-pad up/down | Look up/down |

## Notes

The near plane is intentionally set to `8.0f`, and the camera has a `24.0f` wall margin so room faces do not cross the PSP near clipping plane during normal movement.
