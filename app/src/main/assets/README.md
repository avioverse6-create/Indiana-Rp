# Game assets

Expected runtime asset layout:

- `models/player/`: first selected pedestrian DFF/TXD pair.
- `animations/`: validated IFP clips extracted from the supplied GTA SA archives.
- `hud/`: decoded mobile HUD textures and metadata.
- `world/`: terrain tiles, collision meshes and map metadata.

Do not put the original IMG archives directly into the APK. Extract only the required assets, validate their format, and keep source archives outside the app package. The current native renderer does not yet load DFF, TXD or IFP files; these folders are the agreed runtime layout for the import pipeline.
