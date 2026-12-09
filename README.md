# Indiana-Rp

Android third-person game project using C++17, JNI and OpenGL ES 3.

## First implementation committed
- Landscape Android app and native OpenGL ES renderer.
- Large continuous 800 x 800 ground surface with reference grid.
- Close third-person follow camera.
- Multitouch joystick input, walking/running movement and jump physics.
- Procedural animated test character and initial circular mobile HUD layout.

## Build
Open in Android Studio with Android SDK 35, Android NDK and CMake installed; build the app debug variant.

## Selected first pedestrian
GTA Stuff model ID 29: https://gtastuff.com/models/?id=29
The model's DFF/TXD binaries are not yet integrated. The current character is a procedural test rig.

## Assets still to integrate
- First pedestrian model and texture.
- Original GTA SA IFP/IMG animation clips and animation importer.
- Original mobile HUD texture database, decoded into usable textures and aligned to the GTA SA mobile layout.

## Verification
This is source code for the first engine prototype, not a verified release APK. It has not yet been built or tested on a physical Android device. Touch mapping, movement, camera, model import, animation playback and HUD placement need on-device validation and iteration.
