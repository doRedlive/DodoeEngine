// do@Redlive

#include "dopch.h"

#include "InspectorPanel.h"

#include "presentation/inspector/InspectorViewModel.h"
#include "ui/common/EditorWorkspaceContext.h"
#include "ui/common/EditorIcons.h"
#include "ui/common/QtStringInterop.h"
#include "ui/inspector/EditorJsonWidget.h"
#include "ui/inspector/EditorRemoteWidget.h"
#include "ui/shell/FramelessChrome.h"

#include <set>

#include <QAction>
#include <QAbstractButton>
#include <QCheckBox>
#include <QComboBox>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QImage>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QScreen>
#include <QMap>
#include <QFrame>
#include <QMenu>
#include <QPainter>
#include <QPaintEvent>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QSize>
#include <QToolButton>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidgetAction>
#include <QFileInfo>
#include <QDir>
#include <QDesktopServices>
#include <QUrl>
#include <QApplication>
#include <QClipboard>

#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

namespace cakery {

namespace {

class AssetImagePreview final : public QWidget {
public:
    explicit AssetImagePreview(QImage image, QWidget* parent = nullptr)
        : QWidget(parent), m_image(std::move(image))
    {
        setObjectName(QStringLiteral("inspectorAssetPreview"));
        setMinimumHeight(140);
        setMaximumHeight(220);
        setToolTip(QStringLiteral("%1 x %2 px").arg(m_image.width()).arg(m_image.height()));
    }

protected:
    void paintEvent(QPaintEvent* event) override
    {
        QWidget::paintEvent(event);
        QPainter painter(this);
        painter.fillRect(rect(), palette().color(QPalette::Base));
        constexpr int cell = 8;
        painter.setPen(Qt::NoPen);
        for (int y = 0; y < height(); y += cell) {
            for (int x = 0; x < width(); x += cell) {
                if (((x / cell) + (y / cell)) % 2 == 0) {
                    painter.fillRect(x, y, cell, cell, palette().color(QPalette::AlternateBase));
                }
            }
        }
        if (m_image.isNull()) {
            return;
        }
        QSize target = m_image.size();
        if (target.width() > width() || target.height() > height()) {
            target.scale(QSize(width(), height()), Qt::KeepAspectRatio);
        }
        const QPoint topLeft((width() - target.width()) / 2, (height() - target.height()) / 2);
        painter.drawImage(QRect(topLeft, target), m_image);
    }

private:
    QImage m_image;
};

QString inspectorSectionName(const QString& typeName)
{
    QString name = typeName;
    const int namespaceSeparator = qMax(name.lastIndexOf(QLatin1Char('.')),
                                        name.lastIndexOf(QLatin1Char('+')));
    if (namespaceSeparator >= 0) {
        name = name.mid(namespaceSeparator + 1);
    }
    constexpr auto suffix = "Component";
    if (name.endsWith(QLatin1String(suffix))) {
        name.chop(static_cast<int>(std::char_traits<char>::length(suffix)));
    }
    if (name.endsWith(QLatin1String("2d"), Qt::CaseInsensitive)) {
        name.replace(name.size() - 1, 1, QStringLiteral("D"));
    }
    return name;
}

} // namespace

InspectorPanel::InspectorPanel(EditorWorkspaceContext& context, QWidget* parent)
    : QWidget(parent),
      m_viewModel(create_scope<InspectorViewModel>(
          context.documents(), context.selection(), context.assets(), context.events()))
{
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);

    auto* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    scroll->setFrameShape(QFrame::NoFrame);
    m_scroll = scroll;
    auto* container = new QWidget();
    container->setObjectName(QStringLiteral("inspectorContent"));
    m_layout = new QVBoxLayout(container);
    m_layout->setContentsMargins(8, 8, 8, 8);
    m_layout->setSpacing(8);
    scroll->setWidget(container);
    outer->addWidget(scroll);

    m_viewModelSubscription = ScopedConnection(
        m_viewModel->changed, m_viewModel->changed.connect([this]() { onViewModelChanged(); }));
    auto* runtimeRefresh = new QTimer(this);
    runtimeRefresh->setInterval(200);
    connect(runtimeRefresh, &QTimer::timeout, this, [this]() {
        if (!isVisible() || m_editing || QApplication::activePopupWidget()) return;
        QWidget* focus = QApplication::focusWidget();
        if (focus && isAncestorOf(focus)) return;
        m_viewModel->refreshRuntimeValues();
    });
    runtimeRefresh->start();
    refresh();
}

InspectorPanel::~InspectorPanel()
{
    for (auto* editor : findChildren<EditorJsonWidget*>()) editor->disconnect(this);
    m_viewModel->endInteractiveEdit();
}

void InspectorPanel::onViewModelChanged()
{
    if (m_editing) {
        return;
    }
    m_browserPath.clear();
    refresh();
}

void InspectorPanel::inspectPath(const QString& path)
{
    m_browserPath = path;
    refresh();
}

void InspectorPanel::refresh()
{
    if (m_filter) {
        m_filterText = m_filter->text();
        m_filterFocused = m_filter->hasFocus();
    }
    if (m_scroll) {
        m_scrollPosition = m_scroll->verticalScrollBar()->value();
    }
    const auto restoreViewState = [this]() {
        const auto apply = [this]() {
            if (m_scroll && m_scrollPosition > 0) {
                m_scroll->verticalScrollBar()->setValue(m_scrollPosition);
            }
            if (m_filterFocused && m_filter) {
                m_filter->setFocus(Qt::OtherFocusReason);
            }
            setUpdatesEnabled(true);
            update();
        };
        if (m_scrollPosition <= 0 && !m_filterFocused) {
            apply();
            return;
        }
        QTimer::singleShot(0, this, apply);
    };

    const InspectorAssetModel& assetModel = m_viewModel->asset();
    const InspectorEntityModel& entity = m_viewModel->entity();
    const bool incremental = !assetModel.valid && entity.valid
        && canAppendComponentSections();
    bool updatable = !incremental && !assetModel.valid && entity.valid
        && canUpdateComponentSections();
    if (updatable) {
        const auto hasUnsupportedChange = [](const DynamicArray<InspectorComponentModel>& components,
                                             const DynamicArray<Json>& values) {
            for (Size_t i = 0; i < components.size() && i < values.size(); ++i) {
                if (components[i].value != values[i] && components[i].hasCustomUI) return true;
            }
            return false;
        };
        if (hasUnsupportedChange(entity.nativeComponents, m_frameNativeValues) ||
            hasUnsupportedChange(entity.managedComponents, m_frameManagedValues)) {
            updatable = false;
        }
    }

    if (!incremental && !updatable) {
        setUpdatesEnabled(false);
        QLayoutItem* child = nullptr;
        m_viewModel->endInteractiveEdit();
        while ((child = m_layout->takeAt(0)) != nullptr) {
            if (child->widget()) {
                QObject::disconnect(child->widget(), nullptr, this, nullptr);
                for (QObject* object : child->widget()->findChildren<QObject*>()) {
                    QObject::disconnect(object, nullptr, this, nullptr);
                }
                child->widget()->hide();
                child->widget()->deleteLater();
            }
            delete child;
        }
        m_nativeSections.clear();
        m_managedSections.clear();
        m_nativeSectionIndices.clear();
        m_managedSectionIndices.clear();
        m_addButton = nullptr;
        m_frameEntityValid = false;
        m_frameEntityUuid = 0;
        m_frameMultiSelection.clear();
        m_frameNativeTypes.clear();
        m_frameManagedTypes.clear();
        m_frameNativeValues.clear();
        m_frameManagedValues.clear();
    }

    if (assetModel.valid) {
        const AssetBrowserEntry& asset = assetModel.asset;
        const QString path = ToQString(asset.path);
        const QFileInfo info(path);
        auto* heading = new QWidget(this);
        auto* headingLayout = new QHBoxLayout(heading);
        headingLayout->setContentsMargins(0, 0, 0, 4);
        auto* icon = new QLabel(heading);
        icon->setObjectName(QStringLiteral("inspectorObjectIcon"));
        icon->setFixedSize(40, 40);
        icon->setAlignment(Qt::AlignCenter);
        icon->setPixmap(editorAssetIcon(ToQString(asset.type), path).pixmap(28, 28));
        headingLayout->addWidget(icon);
        auto* title = new QLabel(ToQString(asset.name), heading);
        title->setObjectName(QStringLiteral("inspectorAssetName"));
        title->setWordWrap(true);
        title->setTextFormat(Qt::PlainText);
        headingLayout->addWidget(title, 1);
        auto* options = new QToolButton(heading);
        options->setIcon(editorThemedIcon(QStringLiteral("ellipsis.svg")));
        options->setToolTip(tr("Asset actions"));
        options->setPopupMode(QToolButton::InstantPopup);
        auto* menu = new QMenu(options);
        menu->addAction(tr("Show in Explorer"), this, [path]() {
            QDesktopServices::openUrl(QUrl::fromLocalFile(QFileInfo(path).absolutePath()));
        });
        menu->addAction(tr("Copy Path"), this, [path]() { QApplication::clipboard()->setText(path); });
        menu->addAction(tr("Copy GUID"), this, [guid = asset.uuid]() {
            QApplication::clipboard()->setText(QString::number(static_cast<qulonglong>(guid)));
        });
        options->setMenu(menu);
        headingLayout->addWidget(options);
        m_layout->addWidget(heading);

        auto* meta = new QLabel(tr("%1  |  %2 KB").arg(ToQString(asset.type))
            .arg(info.size() / 1024.0, 0, 'f', 1), this);
        meta->setObjectName(QStringLiteral("inspectorAssetMeta"));
        meta->setToolTip(path);
        m_layout->addWidget(meta);

        QImage image(ToQString(asset.path));
        if (!image.isNull()) {
            meta->setText(meta->text() + tr("  |  %1 x %2").arg(image.width()).arg(image.height()));
            auto* preview = new AssetImagePreview(std::move(image), this);
            m_layout->addWidget(preview);
        }

        auto* detailsToggle = new QToolButton(this);
        detailsToggle->setText(tr("Technical details"));
        detailsToggle->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        detailsToggle->setArrowType(Qt::RightArrow);
        detailsToggle->setCheckable(true);
        auto* details = new QGroupBox(this);
        details->hide();
        connect(detailsToggle, &QToolButton::toggled, details, [details, detailsToggle](bool open) {
            details->setVisible(open);
            detailsToggle->setArrowType(open ? Qt::DownArrow : Qt::RightArrow);
        });
        auto* detailsLayout = new QFormLayout(details);
        const auto addDetailRow = [details, detailsLayout](const QString& label, const QString& value) {
            auto* valueLabel = new QLabel(value, details);
            valueLabel->setWordWrap(true);
            valueLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
            detailsLayout->addRow(label, valueLabel);
        };
        addDetailRow(tr("Path"), ToQString(asset.path));
        addDetailRow(tr("GUID"), QString::number(static_cast<qulonglong>(asset.uuid)));

        if (assetModel.hasImportSettings) {
            const AssetImportSettings& importSettings = assetModel.importSettings;
            auto* importGroup = new QGroupBox(tr("Import Settings"), this);
            auto* importLayout = new QVBoxLayout(importGroup);
            addDetailRow(tr("Importer"), ToQString(importSettings.importer));
            auto* settingsEditor = new EditorJsonWidget(importSettings.settings, importGroup);
            importLayout->addWidget(settingsEditor);
            auto* apply = new QPushButton(tr("Apply"), importGroup);
            apply->setObjectName(QStringLiteral("projectPrimaryButton"));
            apply->setEnabled(false);
            auto* revert = new QPushButton(tr("Revert"), importGroup);
            revert->setEnabled(false);
            const Json originalSettings = importSettings.settings;
            connect(settingsEditor, &EditorJsonWidget::valueChanged, importGroup,
                [settingsEditor, originalSettings, apply, revert]() {
                    const bool changed = settingsEditor->value() != originalSettings;
                    apply->setEnabled(changed);
                    revert->setEnabled(changed);
                });
            connect(revert, &QPushButton::clicked, settingsEditor,
                [settingsEditor, originalSettings, apply, revert]() {
                    settingsEditor->setValue(originalSettings);
                    apply->setEnabled(false);
                    revert->setEnabled(false);
                });
            connect(apply, &QPushButton::clicked, this, [this, settingsEditor]() {
                m_viewModel->applyAssetSettings(settingsEditor->value());
            });
            auto* buttons = new QHBoxLayout();
            buttons->addStretch();
            buttons->addWidget(revert);
            buttons->addWidget(apply);
            importLayout->addLayout(buttons);
            m_layout->addWidget(importGroup);
        }
        m_layout->addWidget(detailsToggle);
        m_layout->addWidget(details);
        m_layout->addStretch();
        restoreViewState();
        return;
    }

    if (!entity.valid) {
        if (!m_browserPath.isEmpty()) {
            const QFileInfo info(m_browserPath);
            auto* icon = new QLabel(this);
            icon->setAlignment(Qt::AlignCenter);
            icon->setPixmap(editorAssetIcon({}, m_browserPath, info.isDir()).pixmap(64, 64));
            icon->setMinimumHeight(88);
            m_layout->addWidget(icon);
            auto* title = new QLabel(info.fileName(), this);
            title->setObjectName(QStringLiteral("inspectorAssetName"));
            title->setTextFormat(Qt::PlainText);
            title->setWordWrap(true);
            m_layout->addWidget(title);
            auto* meta = new QLabel(info.isDir()
                ? tr("Folder  |  %1 items").arg(QDir(m_browserPath).entryList(QDir::AllEntries | QDir::NoDotAndDotDot).size())
                : tr("%1 file  |  %2 KB").arg(info.suffix().toUpper()).arg(info.size() / 1024.0, 0, 'f', 1), this);
            meta->setObjectName(QStringLiteral("inspectorAssetMeta"));
            meta->setToolTip(m_browserPath);
            m_layout->addWidget(meta);
            auto* reveal = new QPushButton(tr("Show in Explorer"), this);
            connect(reveal, &QPushButton::clicked, this, [path = m_browserPath]() {
                const QFileInfo file(path);
                QDesktopServices::openUrl(QUrl::fromLocalFile(file.isDir() ? path : file.absolutePath()));
            });
            m_layout->addWidget(reveal);
            m_layout->addStretch();
            restoreViewState();
            return;
        }
        auto* label = new QLabel(tr("Select an object or asset to inspect."), this);
        label->setObjectName(QStringLiteral("inspectorObjectSubtitle"));
        label->setWordWrap(true);
        m_layout->addWidget(label);
        m_layout->addStretch();
        restoreViewState();
        return;
    }

    QLineEdit* filter = nullptr;
    if (!incremental && !updatable) {
        auto* selectionBar = new QWidget(this);
        selectionBar->setObjectName(QStringLiteral("inspectorSelectionBar"));
        auto* selectionLayout = new QHBoxLayout(selectionBar);
        selectionLayout->setContentsMargins(2, 2, 2, 4);
        selectionLayout->setSpacing(6);

        auto* objectIcon = new QLabel(selectionBar);
        objectIcon->setObjectName(QStringLiteral("inspectorObjectIcon"));
        objectIcon->setFixedSize(26, 26);
        objectIcon->setAlignment(Qt::AlignCenter);
        objectIcon->setPixmap(editorThemedIcon(QStringLiteral("box.svg")).pixmap(16, 16));
        selectionLayout->addWidget(objectIcon);

        m_nameEdit = new QLineEdit(ToQString(entity.name), selectionBar);
        m_nameEdit->setObjectName(QStringLiteral("inspectorObjectName"));
        m_nameEdit->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        connect(m_nameEdit, &QLineEdit::editingFinished, this, [this]() {
            onRenameEntity(m_nameEdit->text());
        });
        selectionLayout->addWidget(m_nameEdit, 1);

        auto* objectMenu = new QMenu(selectionBar);
        QAction* removeEntityAction = objectMenu->addAction(tr("Remove GameObject"));
        connect(removeEntityAction, &QAction::triggered, this, [this]() {
            m_viewModel->deleteSelectedEntity();
        });

        auto* objectMenuBtn = new QToolButton(selectionBar);
        objectMenuBtn->setObjectName(QStringLiteral("inspectorObjectMenu"));
        objectMenuBtn->setIcon(editorIcon(QStringLiteral("chevron-down.svg")));
        objectMenuBtn->setIconSize(QSize(16, 16));
        objectMenuBtn->setCursor(Qt::PointingHandCursor);
        connect(objectMenuBtn, &QToolButton::clicked, objectMenuBtn, [objectMenuBtn, objectMenu]() {
            objectMenu->popup(objectMenuBtn->mapToGlobal(QPoint(0, objectMenuBtn->height())));
        });
        selectionLayout->addWidget(objectMenuBtn);
        m_layout->addWidget(selectionBar);

        filter = new QLineEdit(this);
        filter->setObjectName(QStringLiteral("inspectorFilter"));
        filter->setPlaceholderText(tr("Filter properties"));
        filter->setClearButtonEnabled(true);
        if (!m_filterText.isEmpty()) {
            filter->setText(m_filterText);
        }
        m_filter = filter;
        m_layout->addWidget(filter);
    }

    std::set<String> commonTypes(entity.commonNativeTypes.begin(), entity.commonNativeTypes.end());

    const auto applyFilterToSection = [this](QWidget* section) {
        const QString needle = m_filter ? m_filter->text().trimmed() : QString();
        if (needle.isEmpty()) {
            section->setVisible(true);
            return;
        }
        const auto* header = section->findChild<QPushButton*>(
            QStringLiteral("inspectorSectionHeader"));
        bool matches = header && header->text().contains(needle, Qt::CaseInsensitive);
        if (!matches) {
            const auto widgets = section->findChildren<QWidget*>();
            for (QWidget* widget : widgets) {
                if (const auto* label = qobject_cast<QLabel*>(widget)) {
                    matches = matches || label->text().contains(needle, Qt::CaseInsensitive) ||
                        label->toolTip().contains(needle, Qt::CaseInsensitive);
                } else if (const auto* button = qobject_cast<QAbstractButton*>(widget)) {
                    matches = matches || button->text().contains(needle, Qt::CaseInsensitive) ||
                        button->toolTip().contains(needle, Qt::CaseInsensitive);
                } else if (const auto* edit = qobject_cast<QLineEdit*>(widget)) {
                    matches = matches || edit->text().contains(needle, Qt::CaseInsensitive) ||
                        edit->toolTip().contains(needle, Qt::CaseInsensitive);
                }
                if (matches) {
                    break;
                }
            }
        }
        section->setVisible(matches);
    };

    if (!incremental && !updatable && !entity.multiSelection.empty()) {
        auto* multiLabel = new QLabel(tr("%1 GameObjects selected").arg(entity.multiSelection.size() + 1), this);
        multiLabel->setObjectName(QStringLiteral("inspectorMultiSelection"));
        m_layout->addWidget(multiLabel);
    }

    const auto addComponentSection = [&](const InspectorComponentModel& component,
                                          Size_t index, bool managed) -> QWidget* {
        if (!managed && component.typeName == "IDComponent") {
            return nullptr;
        }
        if (!entity.multiSelection.empty() && !managed &&
            commonTypes.find(component.typeName) == commonTypes.end()) {
            return nullptr;
        }
        const QString componentName = inspectorSectionName(ToQString(component.typeName));
        const auto& expandedState = managed ? m_managedComponentExpanded : m_componentExpanded;
        const bool expanded = (index < expandedState.size()) ? expandedState[index] : true;
        auto* section = new QWidget(this);
        section->setObjectName(QStringLiteral("inspectorSection"));
        section->setAttribute(Qt::WA_StyledBackground, true);
        auto* sectionLayout = new QVBoxLayout(section);
        sectionLayout->setContentsMargins(5, 5, 5, 5);
        sectionLayout->setSpacing(0);

        auto* headerRow = new QWidget(section);
        headerRow->setObjectName(QStringLiteral("inspectorSectionHeaderRow"));
        auto* headerRowLayout = new QHBoxLayout(headerRow);
        headerRowLayout->setContentsMargins(2, 1, 3, 1);
        headerRowLayout->setSpacing(0);

        auto* header = new QPushButton(headerRow);
        header->setObjectName(QStringLiteral("inspectorSectionHeader"));
        header->setText(componentName);
        header->setIcon(editorIcon(expanded ? QStringLiteral("chevron-down.svg")
                                             : QStringLiteral("chevron-right.svg")));
        header->setIconSize(QSize(16, 16));
        header->setCheckable(true);
        header->setChecked(expanded);
        header->setFlat(true);
        headerRowLayout->addWidget(header, 1);

        auto* sectionMenu = new QMenu(section);
        QAction* copyAction = sectionMenu->addAction(tr("Copy Component"));
        QAction* pasteAction = sectionMenu->addAction(tr("Paste Component Values"));
        pasteAction->setEnabled(!component.typeName.empty() &&
                                m_componentClipboardType == component.typeName);
        connect(pasteAction, &QAction::triggered, this, [this, index, managed]() {
            commitComponentValue(index, managed, m_componentClipboardValue);
            QTimer::singleShot(0, this, [this]() { refresh(); });
        });
        connect(sectionMenu, &QMenu::aboutToShow, this, [this, pasteAction, typeName = component.typeName]() {
            pasteAction->setEnabled(!typeName.empty() && m_componentClipboardType == typeName);
        });
        connect(copyAction, &QAction::triggered, this, [this, index, managed]() {
            const auto& current = m_viewModel->entity();
            const auto& components = managed ? current.managedComponents : current.nativeComponents;
            if (index >= components.size()) return;
            m_componentClipboardType = components[index].typeName;
            m_componentClipboardValue = components[index].value;
        });
        sectionMenu->addSeparator();
        QAction* resetAction = sectionMenu->addAction(tr("Reset to Default"));
        Json defaultValue;
        const bool hasDefault = m_viewModel->defaultComponentValue(component.typeName, defaultValue);
        resetAction->setEnabled(hasDefault);
        if (hasDefault) {
            connect(resetAction, &QAction::triggered, this,
                    [this, index, managed, defaultValue]() {
                        commitComponentValue(index, managed, defaultValue);
                        QTimer::singleShot(0, this, [this]() { refresh(); });
                    });
        }
        if (!managed) {
            sectionMenu->addSeparator();
            QAction* moveUpAction = sectionMenu->addAction(tr("Move Up"));
            moveUpAction->setEnabled(index > 0);
            connect(moveUpAction, &QAction::triggered, this, [this, index]() {
                if (m_viewModel->moveComponent(index, -1) &&
                    index > 0 && index < m_componentExpanded.size()) {
                    const bool wasExpanded = m_componentExpanded[index];
                    m_componentExpanded[index] = m_componentExpanded[index - 1];
                    m_componentExpanded[index - 1] = wasExpanded;
                }
            });
            QAction* moveDownAction = sectionMenu->addAction(tr("Move Down"));
            connect(moveDownAction, &QAction::triggered, this, [this, index]() {
                if (m_viewModel->moveComponent(index, 1) &&
                    index + 1 < m_componentExpanded.size()) {
                    const bool wasExpanded = m_componentExpanded[index];
                    m_componentExpanded[index] = m_componentExpanded[index + 1];
                    m_componentExpanded[index + 1] = wasExpanded;
                }
            });
        }
        sectionMenu->addSeparator();
        QAction* removeAction = sectionMenu->addAction(tr("Remove Component"));
        removeAction->setEnabled(managed || component.typeName != "TransformComponent");
        connect(removeAction, &QAction::triggered, this, [this, index, managed]() {
            if (managed) {
                if (index < m_managedComponentExpanded.size()) {
                    m_managedComponentExpanded.erase(
                        m_managedComponentExpanded.begin() + static_cast<std::ptrdiff_t>(index));
                }
                m_viewModel->removeComponent(index, true);
            } else {
                if (index < m_componentExpanded.size()) {
                    m_componentExpanded.erase(
                        m_componentExpanded.begin() + static_cast<std::ptrdiff_t>(index));
                }
                m_viewModel->removeComponent(index, false);
            }
        });

        auto* menuBtn = new QToolButton(headerRow);
        menuBtn->setObjectName(QStringLiteral("inspectorSectionMenu"));
        menuBtn->setIcon(editorIcon(QStringLiteral("ellipsis.svg")));
        menuBtn->setIconSize(QSize(16, 16));
        menuBtn->setToolTip(tr("Component options"));
        menuBtn->setCursor(Qt::PointingHandCursor);
        connect(menuBtn, &QToolButton::clicked, menuBtn, [menuBtn, sectionMenu]() {
            sectionMenu->popup(menuBtn->mapToGlobal(QPoint(0, menuBtn->height())));
        });
        headerRowLayout->addWidget(menuBtn);

        header->setContextMenuPolicy(Qt::CustomContextMenu);
        connect(header, &QWidget::customContextMenuRequested, header, [header, sectionMenu](const QPoint& pos) {
            sectionMenu->popup(header->mapToGlobal(pos));
        });

        sectionLayout->addWidget(headerRow);

        auto* body = new QWidget(section);
        body->setObjectName(QStringLiteral("inspectorSectionBody"));
        body->setVisible(expanded);
        auto* bodyLayout = new QVBoxLayout(body);
        bodyLayout->setContentsMargins(6, 8, 6, 6);
        bodyLayout->setSpacing(4);

        if (component.hasCustomUI) {
            const String typeName = component.typeName;
            EditorRemoteWidget::PropertyContext property;
            property.value = component.value;
            property.fields = component.reflectedFields;
            property.onChanged = [this, index, managed](const Json& value) {
                commitComponentValue(index, managed, value);
            };
            auto* remote = new EditorRemoteWidget(
                [this, typeName](Json& out) {
                    return m_viewModel->getCustomInspectorUI(typeName, out);
                },
                [this, typeName](const String& controlId, const String& eventName,
                                 const Json& value) {
                    m_viewModel->dispatchInspectorEvent(typeName, controlId, eventName, value);
                },
                std::move(property),
                body);
            bodyLayout->addWidget(remote);
        } else {
            auto* editor = component.reflectedFields.empty()
                ? new EditorJsonWidget(component.value, body)
                : new EditorJsonWidget(component.value, component.reflectedFields, entity.assets, body);
            connect(editor, &EditorJsonWidget::interactiveEditStarted, this,
                [this]() { m_viewModel->beginInteractiveEdit(); });
            connect(editor, &EditorJsonWidget::interactiveEditFinished, this,
                [this]() { m_viewModel->endInteractiveEdit(); });
            connect(editor, &EditorJsonWidget::fieldChanged, this,
                    [this, index, managed, editor](const QString& path) {
                commitComponentValue(index, managed, editor->value(), path);
            });
            bodyLayout->addWidget(editor);
        }

        sectionLayout->addWidget(body);
        connect(header, &QPushButton::toggled, this, [this, index, managed, header, body](bool expanded) {
            header->setIcon(editorIcon(expanded ? QStringLiteral("chevron-down.svg")
                                                 : QStringLiteral("chevron-right.svg")));
            body->setVisible(expanded);
            auto& state = managed ? m_managedComponentExpanded : m_componentExpanded;
            if (state.size() <= index) {
                state.resize(index + 1, true);
            }
            state[index] = expanded;
        });

        return section;
    };

    if (updatable) {
        const auto refreshSectionValues = [this](const DynamicArray<InspectorComponentModel>& components,
                                                 const DynamicArray<QPointer<QWidget>>& sections,
                                                 const DynamicArray<Size_t>& sectionIndices,
                                                 const DynamicArray<Json>& values) {
            for (Size_t i = 0; i < components.size() && i < values.size(); ++i) {
                if (components[i].value == values[i]) continue;
                for (Size_t k = 0; k < sections.size() && k < sectionIndices.size(); ++k) {
                    if (!sections[k] || sectionIndices[k] != i) continue;
                    if (auto* editor = sections[k]->findChild<EditorJsonWidget*>()) {
                        editor->setValue(components[i].value);
                    }
                    break;
                }
            }
        };
        refreshSectionValues(entity.nativeComponents, m_nativeSections, m_nativeSectionIndices, m_frameNativeValues);
        refreshSectionValues(entity.managedComponents, m_managedSections, m_managedSectionIndices, m_frameManagedValues);
    } else if (incremental) {
        setUpdatesEnabled(false);
        for (Size_t i = m_frameNativeTypes.size(); i < entity.nativeComponents.size(); ++i) {
            if (auto* section = addComponentSection(entity.nativeComponents[i], i, false)) {
                QWidget* anchor = nullptr;
                if (!m_managedSections.empty() && m_managedSections.front()) {
                    anchor = m_managedSections.front().data();
                } else if (m_addButton) {
                    anchor = m_addButton.data();
                }
                const int position = anchor ? m_layout->indexOf(anchor) : m_layout->count();
                m_layout->insertWidget(position, section);
                m_nativeSections.push_back(section);
                m_nativeSectionIndices.push_back(i);
                applyFilterToSection(section);
            }
        }
        for (Size_t i = m_frameManagedTypes.size(); i < entity.managedComponents.size(); ++i) {
            if (auto* section = addComponentSection(entity.managedComponents[i], i, true)) {
                const int position = m_addButton ? m_layout->indexOf(m_addButton.data())
                                                 : m_layout->count();
                m_layout->insertWidget(position, section);
                m_managedSections.push_back(section);
                m_managedSectionIndices.push_back(i);
                applyFilterToSection(section);
            }
        }
        m_componentExpanded.resize(entity.nativeComponents.size(), true);
        m_managedComponentExpanded.resize(entity.managedComponents.size(), true);
    } else {
        for (Size_t i = 0; i < entity.nativeComponents.size(); ++i) {
            if (auto* section = addComponentSection(entity.nativeComponents[i], i, false)) {
                m_nativeSections.push_back(section);
                m_nativeSectionIndices.push_back(i);
                m_layout->addWidget(section);
            }
        }
        for (Size_t i = 0; i < entity.managedComponents.size(); ++i) {
            if (auto* section = addComponentSection(entity.managedComponents[i], i, true)) {
                m_managedSections.push_back(section);
                m_managedSectionIndices.push_back(i);
                m_layout->addWidget(section);
            }
        }

        m_componentExpanded.resize(entity.nativeComponents.size(), true);
        m_managedComponentExpanded.resize(entity.managedComponents.size(), true);

        connect(filter, &QLineEdit::textChanged, this, [this, applyFilterToSection](const QString&) {
            for (auto& section : m_nativeSections) if (section) applyFilterToSection(section.data());
            for (auto& section : m_managedSections) if (section) applyFilterToSection(section.data());
        });
    }

    if (incremental || updatable) {
        updateSectionsSnapshot();
        restoreViewState();
        return;
    }

    auto* addBtn = new QPushButton(tr("Add Component"), this);
    addBtn->setObjectName(QStringLiteral("inspectorAddButton"));
    addBtn->setCursor(Qt::PointingHandCursor);
    auto* addMenu = new QFrame(addBtn, Qt::Popup);
    addMenu->setObjectName(QStringLiteral("inspectorComponentPicker"));
    addMenu->setProperty("editorWorkspace", true);
    addMenu->setAttribute(Qt::WA_StyledBackground, true);
    addMenu->setFixedSize(320, 360);
    applyRoundedCorners(addMenu, 8);
    auto* pickerLayout = new QVBoxLayout(addMenu);
    auto* search = new QLineEdit(addMenu);
    search->setObjectName(QStringLiteral("inspectorAddSearch"));
    search->setPlaceholderText(tr("Search components..."));
    search->setClearButtonEnabled(true);
    pickerLayout->addWidget(search);
    auto* back = new QToolButton(addMenu);
    back->setText(tr("Back"));
    pickerLayout->addWidget(back);
    auto* list = new QListWidget(addMenu);
    list->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    pickerLayout->addWidget(list, 1);
    const auto populate = [this, addMenu, search, list, back]() {
        list->clear();
        const QString category = addMenu->property("category").toString();
        const QString query = search->text().trimmed();
        back->setVisible(!category.isEmpty() && query.isEmpty());
        QMap<QString, QStringList> groups;
        UnorderedSet<String> existingTypes;
        const auto& current = m_viewModel->entity();
        for (const auto& component : current.nativeComponents) existingTypes.insert(component.typeName);
        for (const auto& component : current.managedComponents) existingTypes.insert(component.typeName);
        for (const String& typeName : m_viewModel->componentTypes()) {
            if (existingTypes.contains(typeName)) continue;
            const QString type = ToQString(typeName);
            QString group = tr("Scripts");
            if (type.contains(QStringLiteral("Collider")) || type.contains(QStringLiteral("Rigidbody"))) group = tr("Physics");
            else if (type.contains(QStringLiteral("Light"))) group = tr("Lighting");
            else if (type.contains(QStringLiteral("Renderer"))) group = tr("Rendering");
            else if (type == QStringLiteral("CameraComponent")) group = tr("Camera");
            else if (type.contains(QStringLiteral("Animator"))) group = tr("Animation");
            else if (type == QStringLiteral("TagComponent") || type == QStringLiteral("TransformComponent")
                || type == QStringLiteral("HierarchyComponent")) group = tr("General");
            groups[group].append(type);
        }
        for (auto it = groups.begin(); it != groups.end(); ++it) {
            if (query.isEmpty() && category.isEmpty()) {
                auto* item = new QListWidgetItem(it.key() + QStringLiteral("  >"), list);
                item->setData(Qt::UserRole + 1, it.key());
                continue;
            }
            if (query.isEmpty() && category != it.key()) continue;
            it.value().sort(Qt::CaseInsensitive);
            for (const QString& type : it.value()) {
                if (!query.isEmpty() && !type.contains(query, Qt::CaseInsensitive)) continue;
                auto* item = new QListWidgetItem(inspectorSectionName(type), list);
                item->setData(Qt::UserRole, type);
                item->setToolTip(type);
            }
        }
        if (list->count() == 0) {
            auto* empty = new QListWidgetItem(tr("No matching components"), list);
            empty->setFlags(Qt::NoItemFlags);
        } else list->setCurrentRow(0);
    };
    connect(search, &QLineEdit::textChanged, addMenu, [populate](const QString&) { populate(); });
    connect(back, &QToolButton::clicked, addMenu, [addMenu, populate]() {
        addMenu->setProperty("category", QString());
        populate();
    });
    const auto activate = [this, addMenu, populate](QListWidgetItem* item) {
        if (!item) return;
        const QString category = item->data(Qt::UserRole + 1).toString();
        if (!category.isEmpty()) {
            addMenu->setProperty("category", category);
            populate();
            return;
        }
        const String typeName = ToDodoeString(item->data(Qt::UserRole).toString());
        if (typeName.empty()) return;
        addMenu->hide();
        const UInt64 uuid = m_viewModel->entity().uuid;
        QTimer::singleShot(0, this, [this, typeName, uuid]() {
            if (m_viewModel->entity().uuid == uuid) m_viewModel->addComponent(typeName);
        });
    };
    connect(list, &QListWidget::itemClicked, addMenu, activate);
    connect(list, &QListWidget::itemActivated, addMenu, activate);
    connect(search, &QLineEdit::returnPressed, addMenu, [list, activate]() { activate(list->currentItem()); });
    connect(addBtn, &QPushButton::clicked, this, [addBtn, addMenu, search, populate]() {
        addMenu->setProperty("category", QString());
        search->clear();
        populate();
        const QRect available = addBtn->screen()->availableGeometry();
        QPoint position = addBtn->mapToGlobal(QPoint(0, addBtn->height()));
        if (position.y() + addMenu->height() > available.bottom())
            position.setY(addBtn->mapToGlobal(QPoint(0, -addMenu->height())).y());
        position.setX(qBound(available.left(), position.x(), available.right() - addMenu->width() + 1));
        position.setY(qMax(available.top(), position.y()));
        addMenu->move(position);
        addMenu->show();
        search->setFocus(Qt::PopupFocusReason);
    });
    m_addButton = addBtn;
    m_layout->addWidget(addBtn);

    m_layout->addStretch();
    updateSectionsSnapshot();
    restoreViewState();
}

bool InspectorPanel::canAppendComponentSections() const
{
    const InspectorEntityModel& entity = m_viewModel->entity();
    if (!m_frameEntityValid || !m_addButton || entity.uuid != m_frameEntityUuid) {
        return false;
    }
    if (entity.multiSelection.size() != m_frameMultiSelection.size()) {
        return false;
    }
    for (Size_t i = 0; i < entity.multiSelection.size(); ++i) {
        if (entity.multiSelection[i] != m_frameMultiSelection[i]) {
            return false;
        }
    }
    const Size_t oldNative = m_frameNativeTypes.size();
    const Size_t oldManaged = m_frameManagedTypes.size();
    if (m_frameNativeValues.size() != oldNative || m_frameManagedValues.size() != oldManaged) {
        return false;
    }
    if (entity.nativeComponents.size() < oldNative ||
        entity.managedComponents.size() < oldManaged) {
        return false;
    }
    if (entity.nativeComponents.size() == oldNative &&
        entity.managedComponents.size() == oldManaged) {
        return false;
    }
    for (Size_t i = 0; i < oldNative; ++i) {
        if (entity.nativeComponents[i].typeName != m_frameNativeTypes[i]) return false;
        if (entity.nativeComponents[i].value != m_frameNativeValues[i]) return false;
    }
    for (Size_t i = 0; i < oldManaged; ++i) {
        if (entity.managedComponents[i].typeName != m_frameManagedTypes[i]) return false;
        if (entity.managedComponents[i].value != m_frameManagedValues[i]) return false;
    }
    return true;
}

bool InspectorPanel::canUpdateComponentSections() const
{
    const InspectorEntityModel& entity = m_viewModel->entity();
    if (!m_frameEntityValid || !m_addButton || entity.uuid != m_frameEntityUuid) {
        return false;
    }
    if (entity.name != m_frameName) {
        return false;
    }
    if (entity.multiSelection.size() != m_frameMultiSelection.size()) {
        return false;
    }
    for (Size_t i = 0; i < entity.multiSelection.size(); ++i) {
        if (entity.multiSelection[i] != m_frameMultiSelection[i]) {
            return false;
        }
    }
    if (entity.nativeComponents.size() != m_frameNativeTypes.size() ||
        entity.managedComponents.size() != m_frameManagedTypes.size()) {
        return false;
    }
    if (m_nativeSectionIndices.size() != m_nativeSections.size() ||
        m_managedSectionIndices.size() != m_managedSections.size()) {
        return false;
    }
    for (Size_t i = 0; i < entity.nativeComponents.size(); ++i) {
        if (entity.nativeComponents[i].typeName != m_frameNativeTypes[i]) return false;
    }
    for (Size_t i = 0; i < entity.managedComponents.size(); ++i) {
        if (entity.managedComponents[i].typeName != m_frameManagedTypes[i]) return false;
    }
    return true;
}

void InspectorPanel::updateSectionsSnapshot()
{
    const InspectorEntityModel& entity = m_viewModel->entity();
    m_frameEntityValid = true;
    m_frameEntityUuid = entity.uuid;
    m_frameName = entity.name;
    m_frameMultiSelection = entity.multiSelection;
    m_frameNativeTypes.clear();
    m_frameNativeValues.clear();
    m_frameNativeTypes.reserve(entity.nativeComponents.size());
    m_frameNativeValues.reserve(entity.nativeComponents.size());
    for (const auto& component : entity.nativeComponents) {
        m_frameNativeTypes.push_back(component.typeName);
        m_frameNativeValues.push_back(component.value);
    }
    m_frameManagedTypes.clear();
    m_frameManagedValues.clear();
    m_frameManagedTypes.reserve(entity.managedComponents.size());
    m_frameManagedValues.reserve(entity.managedComponents.size());
    for (const auto& component : entity.managedComponents) {
        m_frameManagedTypes.push_back(component.typeName);
        m_frameManagedValues.push_back(component.value);
    }
}

void InspectorPanel::onRenameEntity(const QString& name)
{
    m_viewModel->renameEntity(ToDodoeString(name));
}

void InspectorPanel::commitComponentValue(Size_t index, bool managed, const Json& value,
                                          const QString& fieldPath)
{
    m_editing = true;
    m_viewModel->commitComponentValue(
        index, managed, value, fieldPath.isEmpty() ? String() : ToDodoeString(fieldPath));
    m_editing = false;
}

} // namespace cakery
