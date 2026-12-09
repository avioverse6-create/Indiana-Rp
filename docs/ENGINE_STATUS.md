# Indiana-Rp engine status

## Character pipeline
- Native renderer searches for `models/player.dff` and parses supported non-native RenderWare geometry into OpenGL buffers.
- The parser validates RenderWare chunk boundaries and extracts vertex positions, UV0 and triangle indices.
- **Selected model ID 29 (wmydrug) is not bundled yet.** The player DFF/TXD binaries must be present in assets before this can show the requested character.
- Frame hierarchy transforms, HAnim/skin bone weights, TXD decoding and material binding remain unfinished. The current DFF geometry path is not yet a complete GTA pedestrian renderer.

## Animation pipeline
- Added a GTA SA ANP3 IFP reader for compressed bone tracks (bone ID, quaternion, time and optional root translation).
- Added quaternion interpolation, track sampling and clip cross-fading runtime.
- Renderer looks for `anim/ped.ifp` and resolves locomotion/action clip names for idle, walk, run, jump and punch states.
- **The parsed tracks are not yet applied to a skinned DFF skeleton.** Original animation playback on the character is therefore not complete; the runtime and parser are groundwork pending DFF HAnim/skin binding.

## HUD
- Reworked mobile overlay toward GTA SA layout: radar bezel/field, north marker, health/armour bars, cash/clock/weapon slot, left analog stick and right punch/jump/sprint buttons.
- Artwork is vector-drawn and approximate. The original mobile HUD texture archive has not yet been decoded or integrated.

## World and gameplay
- Third-person camera, movement, sprint, jump, landing and punch state logic exist.
- World remains a placeholder ground plane; GTA SA buildings, roads, map tiles and collision data are not integrated.
- Money, health and armour values are display placeholders.

## Asset paths
- `app/src/main/assets/models/player.dff`
- `app/src/main/assets/anim/ped.ifp`
- See `app/src/main/assets/README.md`.

## Validation
No successful Android build or device test is recorded. Do not treat source-level parser code as verified asset compatibility. Actual GTA assets and a successful build/device run are still required.
