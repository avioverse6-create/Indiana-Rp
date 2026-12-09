# Runtime game assets

Original game assets belong here, preserving their source formats and names.

Required:
- models/wmydrug.dff — selected pedestrian model, ID 29.
- models/wmydrug.txd — matching original texture dictionary.
- anim/ — original GTA SA pedestrian IFP animation package(s).
- hud/ — original supplied mobile HUD texture database/archive and decoded texture resources.

The existing DFF and IFP readers are experimental groundwork only. They do not yet implement a complete animated pedestrian: frame hierarchy, HAnim/skin weights, skeleton binding, GPU skinning, TXD decoding and material binding remain unfinished.

The fabricated vector HUD and mannequin fallback have been removed. No drawn substitute is used in their place.
