# Indiana-Rp engine status

## Implemented in source
- Android immersive Activity with OpenGL ES 3 renderer and multitouch input.
- Delta-time player controller with walk/run, jump, landing and punch action states.
- Third-person follow camera and continuous ground surface.
- Initial mobile HUD layout and circular minimap frame (still placeholder artwork).
- RenderWare chunk-boundary reader and a classic non-native DFF geometry parser.
- Native renderer looks for `app/src/main/assets/models/player.dff`, parses supported geometry, uploads vertex/index buffers to OpenGL ES, and draws imported meshes in place of the mannequin when the asset is present.
- Explicit error path for truncated/invalid chunks and unsupported native/platform-specific DFF geometry.

## Important limits
- The selected `wmydrug.dff` and `.txd` binaries are not in the repository. The model path is ready, but that character has not yet been rendered or validated.
- DFF frame hierarchy transforms and skin plugin/bone weights are not yet applied. The current importer is suitable only for geometry that can be drawn in its local coordinates; complex multi-frame pedestrians may appear incorrectly.
- TXD decoding, texture upload/material binding and IFP/ANIM animation playback are not implemented.
- The mobile HUD texture archive has not been decoded into usable images.
- The world is still a ground plane, not the GTA SA map; there are no real buildings, roads, collision meshes or map tiles.
- Money, health and armor are display placeholders, not persistent game state.

## Animation state contract
The player controller exposes IDLE, WALK, RUN, JUMP, LAND and PUNCH states. These currently drive simple procedural fallback motion only. Original GTA SA IFP clips are not yet played or retargeted.

## Asset placement
Put the selected character DFF at `app/src/main/assets/models/player.dff`. See `app/src/main/assets/README.md` for current loader limits. Do not treat the parser being present as proof that an external model file has been imported.

## Validation
No successful Android build or physical-device test has been recorded. The next verification must compile the new native loader and confirm the model path with the actual DFF file.
