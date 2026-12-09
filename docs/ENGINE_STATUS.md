# Indiana-Rp engine status

## Implemented in source
- Android landscape Activity using GLSurfaceView and OpenGL ES 3.
- JNI bridge between Java touch input and C++ renderer.
- Delta-time update loop with clamped frame step.
- Large continuous ground surface and follow camera.
- Analog movement input, walk/run speed states, jump gravity/landing, punch action state.
- Initial circular minimap frame and mobile action-control layout.
- GitHub Actions workflow for building a debug APK.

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
The GitHub Actions workflow runs Gradle 8.9 with JDK 17, Android SDK, NDK and CMake. A successful CI run is required before calling the debug APK build verified. Physical-device validation is still required for touch behavior and graphics.
