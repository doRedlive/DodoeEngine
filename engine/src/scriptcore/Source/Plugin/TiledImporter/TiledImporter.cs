namespace GreenCake.TiledImporter;

using System;
using System.IO;
using System.Text.Json;
using GreenCake.Tilemap;

public static class TiledImporter
{
    private static Entity? s_level1Tilemap;

    public static Tilemap ImportFromFile(string jsonFilePath)
    {
        string fullPath = FilePath.Resolve(jsonFilePath);
        string jsonText = File.ReadAllText(fullPath);
        return ImportFromJson(jsonText, Path.GetDirectoryName(fullPath) ?? ".");
    }

    public static Tilemap ImportFromJson(string json, string baseDir)
    {
        var data = JsonSerializer.Deserialize<TiledMapData>(json);
        if (data == null)
            throw new InvalidOperationException("[TiledImporter] Failed to deserialize map JSON.");

        var tilemap = new Tilemap
        {
            MapWidth = (uint)data.Width,
            MapHeight = (uint)data.Height,
            TileWidth = (uint)data.TileWidth,
            TileHeight = (uint)data.TileHeight
        };

        foreach (var entry in data.Tilesets)
        {
            Tileset? tileset = entry.IsEmbedded
                ? BuildTilesetFromEntry(entry, baseDir)
                : ResolveExternalTileset(entry, baseDir);

            if (tileset != null)
                tilemap.Tilesets.Add(tileset);
        }

        foreach (var layer in data.Layers)
        {
            if (layer.Type != "tilelayer")
                continue;

            tilemap.Layers.Add(new TileLayer
            {
                Name = layer.Name,
                Width = (uint)layer.Width,
                Height = (uint)layer.Height,
                Tiles = ConvertLayerTiles(layer),
                Visible = layer.Visible,
                Opacity = layer.Opacity,
                OffsetX = layer.OffsetX,
                OffsetY = checked(-layer.OffsetY)
            });
        }

        return tilemap;
    }

    private static uint[] ConvertLayerTiles(TiledLayerData layer)
    {
        if (layer.Width <= 0 || layer.Height <= 0)
            return Array.Empty<uint>();
        var result = new uint[checked(layer.Width * layer.Height)];
        var source = layer.Data ?? Array.Empty<uint>();
        for (int y = 0; y < layer.Height; ++y)
        {
            for (int x = 0; x < layer.Width; ++x)
            {
                int input = (layer.Height - 1 - y) * layer.Width + x;
                if (input < source.Length)
                    result[y * layer.Width + x] = source[input] & 0xEFFFFFFFu;
            }
        }
        return result;
    }

    private static Tileset BuildTilesetFromEntry(TiledTilesetEntry entry, string baseDir)
    {
        string imageRelPath = entry.Image ?? string.Empty;
        string imageAbsPath = Path.GetFullPath(Path.Combine(baseDir, imageRelPath));

        return new Tileset
        {
            Name = entry.Name ?? "Tileset",
            FirstGid = (uint)entry.FirstGid,
            TileWidth = (uint)(entry.TileWidth ?? 16),
            TileHeight = (uint)(entry.TileHeight ?? 16),
            Columns = (uint)(entry.Columns ?? 0),
            TileCount = (uint)(entry.TileCount ?? 0),
            Margin = (uint)Math.Max(entry.Margin, 0),
            Spacing = (uint)Math.Max(entry.Spacing, 0),
            ImagePath = imageAbsPath
        };
    }

    private static Tileset? ResolveExternalTileset(TiledTilesetEntry entry, string baseDir)
    {
        string tsxPath = Path.GetFullPath(Path.Combine(baseDir, entry.Source!));

        if (!File.Exists(tsxPath))
        {
            Debug.Log($"[TiledImporter] TSX not found: {tsxPath}");
            return null;
        }

        string tsxJson = File.ReadAllText(tsxPath);
        var tsxEntry = JsonSerializer.Deserialize<TiledTilesetEntry>(tsxJson);
        if (tsxEntry == null)
            return null;

        tsxEntry.FirstGid = entry.FirstGid;
        string tsxDir = Path.GetDirectoryName(tsxPath) ?? baseDir;
        var tileset = BuildTilesetFromEntry(tsxEntry, tsxDir);
        if (tileset != null)
            tileset.Source = tsxPath;
        return tileset;
    }

    [ToolMenuItem("Tiled/Import level1.tmj into Scene")]
    public static void ImportLevel1IntoScene()
    {
        if (s_level1Tilemap != null && s_level1Tilemap.HasComponent<TilemapComponent>())
        {
            Debug.Log("[TiledImporter] level1.tmj is already imported in the active scene.");
            return;
        }

        const string relativePath = "Maps/level1.tmj";
        string fullPath = FilePath.Resolve(relativePath);
        if (!File.Exists(fullPath))
        {
            Debug.LogError($"[TiledImporter] Map file not found: {fullPath}");
            return;
        }

        try
        {
            Tilemap tilemap = ImportFromFile(fullPath);
            s_level1Tilemap = tilemap.InstantiateToScene();
            Debug.Log($"[TiledImporter] Imported '{fullPath}': {tilemap.MapWidth}x{tilemap.MapHeight}, " +
                      $"{tilemap.Tilesets.Count} tileset(s), {tilemap.Layers.Count} layer(s).");
        }
        catch (Exception ex)
        {
            Debug.LogError($"[TiledImporter] Import failed: {ex}");
        }
    }
}
