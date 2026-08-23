# dnSpy Clean-room Reference Guide

The screenshot shows dnSpy opened on `System.Core.dll`, which is a .NET/Mono framework library. That file is not the gameplay code. For gameplay behavior, inspect the game's managed assembly tree and select `Assembly-CSharp`.

## What to open in dnSpy

1. In the assembly explorer, expand `Assembly-CSharp`.
2. Look for project namespaces and classes that describe gameplay systems, such as controllers, triggers, rooms, inventory, UI, audio, saves, or scene loading.
3. Do not copy code from method bodies into this repository.
4. Convert what you observe into short behavior notes written in your own words.
5. Implement those notes from scratch in PSP-native C/C++.

## Safe note format

Use notes like this:

```text
System: Door interaction
Observed behavior:
- Player presses the interaction button near a door.
- A locked door displays a message and plays a short sound.
- An unlocked door starts an opening animation and disables collision after it finishes.
PSP implementation idea:
- Store doors as room entities with a state enum.
- Check distance from player to entity each frame.
- Trigger original/replacement audio by event id.
```

Avoid notes like this:

```text
Do not paste original method bodies, exact class dumps, serialized Unity data, asset paths, copyrighted dialogue, or copied identifiers.
```

## Mapping Unity concepts to PSP systems

| Unity/dnSpy concept | PSP-native replacement |
| --- | --- |
| `MonoBehaviour.Update` | Explicit per-system update functions called from the PSP main loop. |
| `GameObject` and components | Compact entity structs with typed component arrays or fixed pools. |
| Unity scenes | Room files with geometry, spawn points, triggers, and entity lists. |
| Animator controllers | Small state machines with frame timers and event callbacks. |
| Physics colliders | Simple AABB, capsule, grid, or sector collision suited to PSP CPU limits. |
| AudioSource | Lightweight channel manager using licensed/replacement sound ids. |
| UI Canvas | Sprite/text draw list with bitmap fonts. |

## First classes to inspect

Start with broad manager-style classes before looking at small helpers:

- Player or first-person controller classes.
- Input mapping classes.
- Scene, chapter, or level loading classes.
- Save data and checkpoint classes.
- Inventory, objective, item, and interaction classes.
- Enemy AI or scripted event managers.
- UI menu and subtitle/message systems.

For each system, create a short note in `docs/reimplementation-notes/` and then write original PSP code from those notes.

## PSP rewrite order

1. Build a room/entity data model.
2. Add player movement and camera code.
3. Add collision against simple room geometry.
4. Add interactable entities and trigger volumes.
5. Add scripted events through a tiny command system.
6. Add replacement art/audio loading.
7. Optimize memory and streaming for PSP hardware.
