# Indiana-Rp

Android third-person prototype built with Java Activity + C++17 + JNI + OpenGL ES 3.

## Current prototype source
- Landscape Android app with immersive fullscreen.
- OpenGL ES 3 renderer and continuous large ground plane.
- Close third-person follow camera with right-side drag rotation.
- Multitouch role-based controls: analog movement, hold-to-sprint, jump, punch and camera drag.
- Delta-time simulation with gravity, jump arc and landing detection.
- Player motion state machine: IDLE, WALK, RUN, JUMP, LAND, PUNCH.
- Initial mobile HUD overlay: circular minimap frame, money counter, health/armour bars, fist, jump and sprint glyphs.
- GitHub Actions workflow for Android debug APK build.

## Selected first character
GTA Stuff model page ID 29:
https://gtastuff.com/models/?id=29

The currently rendered character is still a procedural mannequin. The model's DFF/TXD files have not been imported yet.

## Asset integration still required
- Add the selected character's DFF and TXD files and implement the RenderWare model/material loader.
- Decode and integrate the supplied GTA SA IFP/IMG animation clips with skeleton/keyframe support.
- Decode the original mobile HUD texture database and replace the temporary vector overlay with the original images/layout.
- Add actual map tiles, world collision, roads/buildings and minimap data.

## Build and verification
Open in Android Studio with Android SDK 35, JDK 17, NDK 27.2 and CMake 3.22.1. The repository has a GitHub Actions debug-build workflow.

The source has not yet been confirmed by a completed successful CI build or tested on a physical Android device. It is not a release APK. Input tuning, graphics, imported assets and performance still require device testing.
