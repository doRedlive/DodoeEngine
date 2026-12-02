// do@Redlive

#include "dopch.h"

#include "EditorHistory.h"

#include "core/document/EditorDocumentModel.h"

#include <utility>
#include <algorithm>

namespace cakery {

void EditorHistory::endMerge() {
    m_merging = false;
    m_undoStack.erase(std::remove_if(m_undoStack.begin(), m_undoStack.end(), [this](const auto& command) {
        return std::find(m_mergeGroup.begin(), m_mergeGroup.end(), command.get()) != m_mergeGroup.end()
            && command->isObsolete();
    }), m_undoStack.end());
    m_mergeGroup.clear();
    emitChanged();
}

EditorCommand* EditorHistory::execute(Scope<EditorCommand> command, EditorDocumentModel& model) {
    if (!command) {
        return nullptr;
    }
    const UInt64 revisionBefore = model.revision();
    if (!command->execute(model)) {
        return nullptr;
    }
    if (model.revision() == revisionBefore) {
        return nullptr;
    }

    if (m_merging) {
        for (auto it = m_mergeGroup.rbegin(); it != m_mergeGroup.rend(); ++it) {
            if ((*it)->mergeWith(*command)) {
                return *it;
            }
        }
    }

    if (m_merging) {
        m_mergeGroup.push_back(command.get());
    }
    m_undoStack.push_back(std::move(command));
    m_redoStack.clear();
    emitChanged();
    return m_undoStack.back().get();
}

bool EditorHistory::undo(EditorDocumentModel& model) {
    if (m_undoStack.empty()) {
        return false;
    }
    m_mergeGroup.clear();
    Scope<EditorCommand> command = std::move(m_undoStack.back());
    m_undoStack.pop_back();
    const UInt64 revisionBefore = model.revision();
    command->revert(model);
    if (model.revision() == revisionBefore) {
        m_undoStack.push_back(std::move(command));
        return false;
    }
    m_redoStack.push_back(std::move(command));
    emitChanged();
    return true;
}

bool EditorHistory::redo(EditorDocumentModel& model) {
    if (m_redoStack.empty()) {
        return false;
    }
    m_mergeGroup.clear();
    Scope<EditorCommand> command = std::move(m_redoStack.back());
    m_redoStack.pop_back();
    const UInt64 revisionBefore = model.revision();
    if (!command->execute(model)) {
        m_redoStack.push_back(std::move(command));
        return false;
    }
    if (model.revision() == revisionBefore) {
        m_redoStack.push_back(std::move(command));
        return false;
    }
    m_undoStack.push_back(std::move(command));
    emitChanged();
    return true;
}

void EditorHistory::clear() {
    m_merging = false;
    m_undoStack.clear();
    m_redoStack.clear();
    m_mergeGroup.clear();
    emitChanged();
}

String EditorHistory::undoLabel() const {
    if (m_undoStack.empty()) {
        return {};
    }
    return m_undoStack.back()->label();
}

String EditorHistory::redoLabel() const {
    if (m_redoStack.empty()) {
        return {};
    }
    return m_redoStack.back()->label();
}

ScopedConnection EditorHistory::subscribe(std::function<void()> onChange) {
    return ScopedConnection(m_changed, m_changed.connect(std::move(onChange)));
}

void EditorHistory::emitChanged() const {
    m_changed.fire();
}

} // namespace cakery
