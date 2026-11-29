# Courtyard asset credits

## Sponza architecture

- Model: Sponza Atrium, Frank Meinl / Crytek, 2010; inspired by Marko Dabrovic's original.
- Source: [Morgan McGuire Computer Graphics Archive](https://casual-effects.com/data/).
- [Source archive](https://casual-effects.com/g3d/data10/common/model/crytek_sponza/sponza.zip).
- The archive lists CC BY 3.0. The original distribution notice is retained verbatim in
  `SPONZA_COPYRIGHT.txt`; it describes the model's donation for radiosity and use in various renderers.
- Conversion/corrections in the source archive: Morgan McGuire.
- Local changes: OBJ converted to GLB, triangulated, normalized to meters, textures limited to 2K,
  height maps converted to tangent-space normal maps, original opacity masks preserved.
- Citation requested by the archive: Morgan McGuire, Computer Graphics Archive, July 2017,
  https://casual-effects.com/data.

## Furniture, sculpture and plants

All from [Poly Haven](https://polyhaven.com/), CC0-1.0. Individual URLs are retained in `manifest.json`.

- ArmChair_01
- CoffeeTable_01
- marble_bust_01
- potted_plant_01
- potted_plant_02
- antique_ceramic_vase_01
- wooden_crate_01
- wine_barrel_01
- book_encyclopedia_set_01

The original 1K glTF textures and meshes are packed into single GLB files.
For the open reference site, dielectric metallic factors are explicitly zeroed and
roughness maps are remapped into documented matte ranges while preserving texture variation.
Source map bytes remain embedded; added maps are named with a `matte` suffix.
Details are recorded in `material_adjustments.json`.
GlassVase and BrassVase are material variants of antique_ceramic_vase_01, with the same CC0 license.

## Human characters and hair

- Models: VRoid Studio beta HairSample_Female and HairSample_Male, pixiv.
- Source: [VRM samples repository](https://github.com/madjin/vrm-samples/tree/master/vroid/beta).
- Each original file explicitly embeds `licenseName: CC0`; metadata is retained in
  `CharacterFemale.LICENSE.json` and `CharacterMale.LICENSE.json`.
- Local changes: VRM container repackaged as standard GLB, toon/unlit extensions removed in favor
  of lit PBR materials, source textures and hair cutout masks retained, arms lowered into a static pose.
- No character controls, animation playback, expressions or hair simulation are included.

## Service robot

- Model: Godot TPS demo player, Juan Linietsky and Fernando Miguel Calabró, 2018.
- Source: [Godot TPS demo](https://github.com/godotengine/tps-demo).
- License: CC BY 3.0 for assets. Full notice retained in `TPS_CHARACTER_LICENSE.md`.
- Local changes: animation data removed; displayed as a static model (`Explorer.glb`).

## Other assets

The small flight helmet exhibit and wood/concrete surface textures were downloaded during the
original setup. Their credits and licenses are in `../ATTRIBUTION.md`.
The large matte ground is project-authored static geometry. Previous benches, planting beds,
sculpture bases and water basin have been removed from the active scene.
