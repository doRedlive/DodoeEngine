// do@Redlive

#pragma once

#include <QString>
#include <QObject>

#include "runtime/function/tag/tag_manager.h"
#include "ui/common/QtStringInterop.h"

namespace cakery {

    inline QString editorLayerName(int index)
    {
        if (index < 0 || index > 31) {
            return QObject::tr("Layer %1").arg(index);
        }
        const dodoe::String& name = dodoe::TagManager::Self().getLayerName(static_cast<std::size_t>(index));
        if (name.empty()) {
            return QObject::tr("Layer %1").arg(index);
        }
        return ToQString(name);
    }

} // namespace cakery
