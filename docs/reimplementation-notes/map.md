# Map System Notes

System: PSP map prototype

Observed goal:
- The PSP version needs heavily optimized map data rather than direct Unity scene data.
- Large or detailed source maps should be converted into compact rooms, collision rectangles, low-poly meshes, and streamed sections.

PSP implementation idea:
- Start with small room chunks instead of full Unity scenes.
- Keep collision separate from render geometry.
- Use simple AABB/rectangle collision while prototyping player movement.
- Convert source levels into a legal, original intermediate format outside this repository.
- Store only original or authorized optimized data in the final project.

Current prototype:
- Adds a built-in test room with rectangular walls.
- Moves the player with analog input.
- Uses radius-vs-rectangle collision.
- Draws a debug ASCII minimap through `pspDebugScreenPrintf`.

Optimization checklist:
- Remove invisible faces.
- Merge static meshes by material.
- Bake lighting into vertex colors or small textures.
- Use texture atlases with PSP-friendly dimensions.
- Split maps into rooms/sectors to fit RAM and VRAM.
- Replace expensive Unity physics with simple collision primitives.
