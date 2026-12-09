# Game assets

The native renderer now checks for this optional player model at startup:

- `models/player.dff` — RenderWare DFF clump with non-native geometry.

Place the selected character's DFF at that exact path. The current loader validates RenderWare chunk boundaries, extracts classic non-native vertex positions and triangle indices, uploads geometry to OpenGL ES, and draws it instead of the temporary mannequin.

## Current importer limits

- DFF geometry is currently loaded without TXD materials/textures.
- Frame hierarchy transforms, skin plugin bone weights, and IFP animation playback are not yet applied. A multi-frame or skinned GTA pedestrian may therefore not look correct yet.
- Native/platform-specific DFF geometry is rejected explicitly.
- The model is optional; when absent, the renderer uses its procedural fallback character.

The original GTA mobile HUD texture archive and map/collision resources are not included in this repository. Do not rename unrelated files to these paths; add the actual extracted resource files when available.
