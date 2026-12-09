# Indiana-Rp engine status

## Implemented in source
- Android landscape Activity using GLSurfaceView and OpenGL ES 3.
- Multitouch GameView implementation is present in MainActivity; the missing inner GameView class has been restored.
- JNI bridge between Java touch input and C++ renderer.
- Delta-time update loop with clamped frame step.
- Large continuous ground surface and follow camera.
- Analog movement input, walk/run speed states, jump gravity/landing, punch action state.
- Initial circular minimap frame and mobile action-control layout.
- GitHub Actions workflow for building a debug APK; checkout now configures Git SHA-256 object format to match this repository.

## Not yet implemented
- Real RenderWare DFF/TXD importer and material/texture binding.
- IFP/ANIM archive reader, skeleton hierarchy, keyframe interpolation and retargeting.
- Decoding the supplied mobile HUD texture database and matching exact GTA SA mobile positions/icons.
- Real map data, collision world, buildings, roads, navigation and minimap map tiles.
- Persistent money/health/armor/game state.
- On-device performance profiling, device compatibility testing and regression tests.

## Animation state contract
The player controller exposes the states needed by the eventual animation graph:
- IDLE when input magnitude is below the dead zone.
- WALK when moving and sprint is not held.
- RUN when sprint is held.
- JUMP while airborne.
- LAND on ground contact after an airborne state.
- PUNCH for the short attack action window.

The current mannequin is a visual placeholder and does not play the supplied GTA animation files. No claim of animation integration should be made until IFP parsing and a compatible skeleton are working.

## First selected character
GTA Stuff model page ID 29. The corresponding DFF/TXD files must be added to the runtime asset directory after retrieval and validation. The page selection does not mean the binary model has already been imported.

## Build validation
The previous CI attempt did not reach Gradle: actions/checkout failed with `fatal: mismatched algorithms: client sha1; server sha256`. The workflow now sets `init.defaultObjectFormat=sha256` before checkout. The C++ source also contained literal escaped line breaks and MainActivity referenced a missing inner GameView; both source defects have been corrected. No new build has been run, as implementation work is being prioritized. A successful CI run is required before calling the APK verified. Physical-device validation is still required for touch behavior and graphics.
