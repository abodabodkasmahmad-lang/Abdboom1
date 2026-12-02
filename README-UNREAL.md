# Unreal Engine 5 Open-World Foundation

This repository contains an early C++ starter foundation for a new original open-world game. It is not a finished game and does not include GTA assets, a finished city map, character art, animation packs, vehicle models, interiors, or compiled builds.

## Cinematic camera pass

The third-person character now has a collision-aware spring arm, smooth camera lag, shoulder framing, subtle post-process vignette/grain, and a smoothly animated field of view and follow distance when sprinting. Lumen, virtual shadow maps, TSR, and common post-processing features are configured as engine starting points. Actual visual results depend on hardware, engine settings, level lighting, and the art assets added in Unreal Editor.

## Open in Unreal Engine

Open `CityOpenWorld.uproject` in Unreal Engine 5.4 or newer and allow the editor to generate/build project files. Use a licensed Unreal asset pack or original models for high-quality environments and characters. Create a World Partition level in the editor and add the project character/game mode to the level.

## Still to build

- Detailed original city map, terrain, roads, building exteriors and enterable interiors.
- Licensed or original high-detail character/vehicle assets, skeletal meshes, materials, and animation blueprints.
- Traffic, pedestrian AI, doors, interaction systems, missions, audio, weather, and save/load.
- A packaged and tested game build.

The project is an original work and does not include proprietary Grand Theft Auto maps, characters, code, or assets.
