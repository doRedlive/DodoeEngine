// do@Redlive
#include "dopch.h"
#include "TilemapOverlay.h"
#include "SceneOverlayGeometry.h"
#include "services/TilePaintService.h"
#include "services/TileCoord.h"
#include "runtime/function/world/scene.h"
#include "runtime/function/world/components/tilemap/tile_layer_component.h"
#include "runtime/function/world/entity.h"
#include "runtime/function/world/components/tilemap/tilemap_component.h"
#include <algorithm>
#include <cmath>

using namespace dodoe;
namespace cakery {
using namespace scene_overlay;
void drawTilemapOverlay(GizmoChannelData& data, const TilePaintService& paint, Entity tilemap)
{
    const auto& comp = tilemap.getComponent<TilemapComponent>();
    Entity layer = tilemap.getScene()->tryGetEntityByUUID(paint.activeLayer());
    const auto* layerComp = layer.valid() && layer.hasComponent<TileLayerComponent>()
        ? &layer.getComponent<TileLayerComponent>() : nullptr;
    const int gw = static_cast<int>(layerComp ? layerComp->layer_width : comp.map_width);
    const int gh = static_cast<int>(layerComp ? layerComp->layer_height : comp.map_height);
    const Vector2f cellSize = comp.getCellSize();
    const float mapW = static_cast<float>(gw) * cellSize.x;
    const float mapH = static_cast<float>(gh) * cellSize.y;
    const Matrix4f grid = TileCoord::gridToWorld(tilemap, layer);
    auto addLine = [&data, &grid](const Vector3f& a, const Vector3f& b, const Color& color) {
        scene_overlay::AddLine(data, Vector3f(grid * Vector4f(a, 1.0f)),
                               Vector3f(grid * Vector4f(b, 1.0f)), color);
    };

    const Color borderColor{1.0f, 1.0f, 1.0f, 0.9f};
    const Color gridColor{1.0f, 1.0f, 1.0f, 0.10f};
    const Color ghostColor{0.25f, 1.0f, 0.35f, 1.0f};
    const Color selectColor{1.0f, 0.82f, 0.3f, 1.0f};


    auto addCellRect = [&addLine, &cellSize](int cellX, int cellY, int cellsW, int cellsH,
                                      const Color& color) {
        const float x0 = static_cast<float>(cellX) * cellSize.x;
        const float y0 = static_cast<float>(cellY) * cellSize.y;
        const float x1 = x0 + static_cast<float>(cellsW) * cellSize.x;
        const float y1 = y0 + static_cast<float>(cellsH) * cellSize.y;
        addLine(Vector3f(x0, y0, 0.0f), Vector3f(x1, y0, 0.0f), color);
        addLine(Vector3f(x1, y0, 0.0f), Vector3f(x1, y1, 0.0f), color);
        addLine(Vector3f(x1, y1, 0.0f), Vector3f(x0, y1, 0.0f), color);
        addLine(Vector3f(x0, y1, 0.0f), Vector3f(x0, y0, 0.0f), color);
    };

    addLine(Vector3f(0.0f, 0.0f, 0.0f), Vector3f(mapW, 0.0f, 0.0f), borderColor);
    addLine(Vector3f(mapW, 0.0f, 0.0f), Vector3f(mapW, mapH, 0.0f), borderColor);
    addLine(Vector3f(mapW, mapH, 0.0f), Vector3f(0.0f, mapH, 0.0f), borderColor);
    addLine(Vector3f(0.0f, mapH, 0.0f), Vector3f(0.0f, 0.0f, 0.0f), borderColor);

    if (gw <= 256 && gh <= 256) {
        for (int x = 1; x < gw; ++x) {
            const float px = static_cast<float>(x) * cellSize.x;
            addLine(Vector3f(px, 0.0f, 0.0f), Vector3f(px, mapH, 0.0f), gridColor);
        }
        for (int y = 1; y < gh; ++y) {
            const float py = static_cast<float>(y) * cellSize.y;
            addLine(Vector3f(0.0f, py, 0.0f), Vector3f(mapW, py, 0.0f), gridColor);
        }
    }

    const TileTool tool = paint.tool();
    if (tool == TileTool::Select) {
        if (paint.isMoving() && paint.hasAnchor()) {
            addCellRect(paint.selectionX(), paint.selectionY(),
                        paint.selectionW(), paint.selectionH(), gridColor);
            addCellRect(paint.selectionX() + paint.moveDeltaX(),
                        paint.selectionY() + paint.moveDeltaY(),
                        paint.selectionW(), paint.selectionH(), selectColor);
        } else if (paint.isSelecting() && paint.hasAnchor()) {
            const int x0 = std::min(paint.anchorX(), paint.lastX());
            const int y0 = std::min(paint.anchorY(), paint.lastY());
            const int w = std::abs(paint.lastX() - paint.anchorX()) + 1;
            const int h = std::abs(paint.lastY() - paint.anchorY()) + 1;
            addCellRect(x0, y0, w, h, selectColor);
        } else if (paint.hasSelection()) {
            addCellRect(paint.selectionX(), paint.selectionY(),
                        paint.selectionW(), paint.selectionH(), selectColor);
        }
        data.has_data = true;
        return;
    }

    const TileBrush& brush = paint.brush();
    if (paint.hasAnchor() && (tool == TileTool::Line || tool == TileTool::Rect)) {
        const int ax = paint.anchorX();
        const int ay = paint.anchorY();
        const int lx = paint.lastX();
        const int ly = paint.lastY();
        if (tool == TileTool::Rect) {
            const int x0 = std::min(ax, lx);
            const int y0 = std::min(ay, ly);
            const int w = std::abs(lx - ax) + brush.w;
            const int h = std::abs(ly - ay) + brush.h;
            addCellRect(x0, y0, w, h, ghostColor);
        } else {
            int x = ax;
            int y = ay;
            const int dx = lx > ax ? lx - ax : ax - lx;
            const int dy = ly > ay ? ly - ay : ay - ly;
            const int sx = ax < lx ? 1 : -1;
            const int sy = ay < ly ? 1 : -1;
            int err = dx - dy;
            for (;;) {
                addCellRect(x, y, brush.w, brush.h, ghostColor);
                if (x == lx && y == ly) break;
                const int e2 = 2 * err;
                if (e2 > -dy) { err -= dy; x += sx; }
                if (e2 < dx)  { err += dx; y += sy; }
            }
        }
    } else if (paint.hasHover()) {
        addCellRect(paint.hoverX(), paint.hoverY(), brush.w, brush.h, ghostColor);
    }

    data.has_data = true;
}
} // namespace cakery
