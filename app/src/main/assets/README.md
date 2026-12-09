# Runtime game assets

Add the selected player model here:
- `models/player.dff` — RenderWare DFF clump.

Add the original San Andreas pedestrian animation package here:
- `anim/ped.ifp` — GTA SA ANP3 package (the default ped animation set).

The runtime now has a bounded non-native DFF geometry reader and an ANP3 reader for compressed quaternion/keyframe tracks. The animation player supports interpolation and cross-fades. The renderer loads ped.ifp and resolves common state clips.

## Still required for a real animated GTA character
- DFF frame hierarchy and HAnim plugin parsing.
- Skin plugin bone weights and per-frame skinning.
- Mapping IFP bone IDs to DFF HAnim nodes, then applying sampled animation poses to the skeleton.
- TXD dictionary decoding and texture/material binding.

The HUD is currently drawn with vector primitives in Android Canvas to establish GTA SA mobile placement. The original mobile HUD texture database has not been decoded yet.
