// do@Redlive

#include "dopch.h"

#include "TileLayersViewModel.h"

#include "core/bridge/EditorCommands.h"

namespace cakery {

TileLayersViewModel::TileLayersViewModel(EditorSession& session)
    : m_session(session)
{
    m_selectionSubscription = m_session.events().subscribe<SelectionChangedEvent>(
        [this](const SelectionChangedEvent&) { refresh(); });
    m_documentSubscription = m_session.events().subscribe<DocumentChangedEvent>(
        [this](const DocumentChangedEvent&) { refresh(); });
    m_tileModeSubscription = m_session.events().subscribe<TileEditModeChangedEvent>(
        [this](const TileEditModeChangedEvent&) { refresh(); });
    refresh();
}

void TileLayersViewModel::refresh()
{
    Json state;
    const bool valid = m_session.queryTilemapState(String(), state);
    if (!valid) {
        state = Json();
    }
    if (state == m_queryState) {
        return;
    }
    m_queryState = std::move(state);

    TileLayersSnapshot next;
    next.valid = valid;
    if (next.valid) {
        next.activeLayer = m_queryState.contains("active_layer")
            ? m_queryState["active_layer"].get<UInt64>()
            : 0;
        if (m_queryState.contains("layers") && m_queryState["layers"].is_array()) {
            for (const auto& entry : m_queryState["layers"]) {
                TileLayerRow row;
                row.uuid = entry.value("uuid", UInt64(0));
                row.name = entry.value("name", String());
                row.visible = entry.value("visible", true);
                row.opacity = entry.value("opacity", 1.0f);
                next.layers.push_back(std::move(row));
            }
        }
    }
    m_snapshot = std::move(next);
    notifyChanged();
}

void TileLayersViewModel::addLayer(const String& name)
{
    m_session.commandBus().execute(TilemapLayerAddCommand{name});
}

void TileLayersViewModel::removeLayer(UInt64 uuid)
{
    m_session.commandBus().execute(TilemapLayerRemoveCommand{uuid});
}

void TileLayersViewModel::moveLayer(UInt64 uuid, bool up)
{
    m_session.commandBus().execute(TilemapLayerMoveCommand{uuid, up});
}

void TileLayersViewModel::activateLayer(UInt64 uuid)
{
    m_session.commandBus().execute(TilemapLayerActiveCommand{uuid});
}

void TileLayersViewModel::setLayerVisible(UInt64 uuid, bool visible)
{
    m_session.commandBus().execute(TilemapLayerVisibleCommand{uuid, visible});
}

void TileLayersViewModel::setLayerOpacity(UInt64 uuid, float opacity)
{
    m_session.commandBus().execute(TilemapLayerOpacityCommand{uuid, opacity});
}

void TileLayersViewModel::renameLayer(UInt64 uuid, const String& name)
{
    m_session.commandBus().execute(TilemapLayerRenameCommand{uuid, name});
}

} // namespace cakery
