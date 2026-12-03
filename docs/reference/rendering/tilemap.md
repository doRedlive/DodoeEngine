# Tilemap rendering conventions

TilemapComponent owns the grid's pixel dimensions and `pixels_per_unit`. The default is 1 so existing pixel-coordinate scenes retain their layout. A 16-pixel cell with PPU 16 spans one world unit. Use the same PPU on regular sprites that need to match the map; texture importer defaults do not implicitly rescale a tilemap.

Tileset tile dimensions describe the source rectangle and image size. Images retain that size and align to the bottom-left of their cell. A 32×48 tree can extend beyond a 16×16 cell. Diagonal transforms exchange the displayed dimensions of rectangular images. Atlas UVs account for margin, spacing and the texture loader's vertical flip; tile-local flips never change the source rectangle.

Layer offsets are signed pixels in engine Y-up coordinates. Tiled import reverses map rows and negates the source Y offset. Rendering, the paint grid, screen picking and edit-mode camera focus share the layer's world transform and offset. Planar XY affine transforms, including parent scale, rotation, reflection and shear, are supported by tile instances. Arbitrarily tilted 3D tile planes are not represented by the 2D instance layout.

TileLayerComponent and SpriteRendererComponent share `sorting_layer` and `order_in_layer`. Higher values draw later. Tile layers default to sorting layer -1; ordinary sprites default to 0. Set a foreground tile layer to 1 to draw it above ordinary sprites. Tile layers also add their ordinal among tile-layer siblings to their order, preserving the layer panel's ordering. Both sorting coordinates clamp to the signed 16-bit range. This is layer sorting, not per-tile Y sorting.

Each 32×32 chunk has a stable identity derived from the map, layer and chunk coordinates. The renderer checks content and rendering-state signatures, including atlas layout, transforms, opacity and sorting. Only changed chunks are reconstructed and submitted. Raw tile-array writes are detected, even without a dirty notification. Content checking still scans the tile arrays each update; this is not a constant-time dirty-region tracker.

Chunk bounds enclose the actual rendered images after transformation, including oversized tiles. Disabled, invisible and fully transparent layers submit no chunks. Missing or invalid atlases are skipped rather than aliased to texture slot zero, and failed resource resolutions are retried with a delay. Failed tileset loads do not create cached empty runtime objects.

Regression cases are in `tests/unit/render/test_tile_render_geometry.cpp` and `tests/unit/editor/test_tile_coord.cpp`. Visual acceptance cases:

- Reopen FarmWorld: both maps have ground, and town starts at X=560.
- Paint the first cell: image, outline and picked cell agree.
- Move, rotate and scale a map and a layer, including a negative offset.
- Match a tile and sprite at the same PPU; place an oversized tree and move the camera across chunk edges.
- Exercise all eight flip combinations with a labeled, asymmetric tile.
- Change opacity, disable a layer, reorder layers, and move a foreground layer above a sprite.
- Paint or erase a tile, undo it, replace a same-sized tile array, then reload the scene.
