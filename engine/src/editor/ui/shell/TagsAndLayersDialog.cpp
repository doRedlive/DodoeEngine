// do@Redlive

#include "TagsAndLayersDialog.h"

#include "runtime/core/log/log_system.h"
#include "runtime/function/tag/tag_manager.h"
#include "ui/common/QtStringInterop.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QWidget>

namespace cakery {

    namespace {
        QString layerDisplayName(std::size_t index) {
            const dodoe::String& name = dodoe::TagManager::Self().getLayerName(index);
            return name.empty() ? QObject::tr("Layer %1").arg(static_cast<int>(index)) : ToQString(name);
        }
    }

    TagsAndLayersDialog::TagsAndLayersDialog(QWidget* parent)
        : QDialog(parent)
    {
        auto& tag_manager = dodoe::TagManager::Self();
        setWindowTitle(tr("Project Settings - Tags and Layers"));
        setModal(true);
        resize(440, 620);

        auto* layout = new QVBoxLayout(this);

        auto* tagsLabel = new QLabel(tr("Tags"), this);
        layout->addWidget(tagsLabel);

        auto* tagsRow = new QWidget(this);
        auto* tagsLayout = new QHBoxLayout(tagsRow);
        tagsLayout->setContentsMargins(0, 0, 0, 0);
        m_tagList = new QListWidget(tagsRow);
        for (const dodoe::String& tag : tag_manager.getTags()) {
            m_tagList->addItem(ToQString(tag));
        }
        tagsLayout->addWidget(m_tagList, 1);

        auto* tagButtons = new QVBoxLayout();
        auto* addTagButton = new QPushButton(tr("+"), tagsRow);
        auto* removeTagButton = new QPushButton(tr("-"), tagsRow);
        connect(addTagButton, &QPushButton::clicked, this, &TagsAndLayersDialog::addTag);
        connect(removeTagButton, &QPushButton::clicked, this, &TagsAndLayersDialog::removeSelectedTag);
        tagButtons->addWidget(addTagButton);
        tagButtons->addWidget(removeTagButton);
        tagButtons->addStretch(1);
        tagsLayout->addLayout(tagButtons);
        layout->addWidget(tagsRow, 1);

        auto* layersLabel = new QLabel(tr("Layers"), this);
        layout->addWidget(layersLabel);

        auto* scroll = new QScrollArea(this);
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        auto* container = new QWidget(scroll);
        auto* form = new QFormLayout(container);
        form->setContentsMargins(0, 0, 0, 0);
        form->setHorizontalSpacing(8);

        m_nameEdits.resize(dodoe::TagManager::LayerCount);
        for (std::size_t i = 0; i < dodoe::TagManager::LayerCount; ++i) {
            auto* edit = new QLineEdit(layerDisplayName(i), container);
            edit->setPlaceholderText(tr("Layer %1").arg(static_cast<int>(i)));
            form->addRow(tr("Layer %1").arg(static_cast<int>(i)), edit);
            m_nameEdits[i] = edit;
        }

        scroll->setWidget(container);
        layout->addWidget(scroll, 2);

        auto* buttons = new QDialogButtonBox(
            QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
        connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
        layout->addWidget(buttons);
    }

    void TagsAndLayersDialog::addTag() {
        bool ok = false;
        const QString name = QInputDialog::getText(this, tr("Add Tag"), tr("Tag name"),
            QLineEdit::Normal, QString(), &ok);
        if (!ok || name.trimmed().isEmpty()) {
            return;
        }
        const QString trimmed = name.trimmed();
        if (m_tagList->findItems(trimmed, Qt::MatchExactly).isEmpty()) {
            m_tagList->addItem(trimmed);
        }
    }

    void TagsAndLayersDialog::removeSelectedTag() {
        const auto selected = m_tagList->selectedItems();
        for (QListWidgetItem* item : selected) {
            delete m_tagList->takeItem(m_tagList->row(item));
        }
    }

    void TagsAndLayersDialog::accept() {
        auto& tag_manager = dodoe::TagManager::Self();

        for (std::size_t i = 0; i < dodoe::TagManager::LayerCount; ++i) {
            tag_manager.setLayerName(i, ToDodoeString(m_nameEdits[i]->text().trimmed()));
        }

        dodoe::DynamicArray<dodoe::String> tags{};
        for (int i = 0; i < m_tagList->count(); ++i) {
            tags.push_back(ToDodoeString(m_tagList->item(i)->text()));
        }
        tag_manager.setTags(std::move(tags));

        if (!tag_manager.save()) {
            DO_ERROR("TagsAndLayersDialog: failed to save project settings");
        }
        QDialog::accept();
    }

} // namespace cakery
