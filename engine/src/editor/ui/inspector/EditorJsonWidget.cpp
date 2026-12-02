// do@Redlive

#include "ui/common/QtStringInterop.h"

#include "dopch.h"

#include "EditorJsonWidget.h"

#include "EditorLayers.h"
#include "InspectorWidgets.h"
#include "ui/shell/FramelessChrome.h"

#include "runtime/function/tag/tag_manager.h"

#include <QCheckBox>
#include <QColor>
#include <QComboBox>
#include <QCoreApplication>
#include <QDoubleSpinBox>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QFile>
#include <QFormLayout>
#include <QFrame>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QLabel>
#include <QKeyEvent>
#include <QImage>
#include <QIcon>
#include <QLineEdit>
#include <QListView>
#include <QListWidget>
#include <QMenu>
#include <QMimeData>
#include <QMouseEvent>
#include <QPushButton>
#include <QStyleOptionToolButton>
#include <QStylePainter>
#include <QPointer>
#include <QPixmap>
#include <QSizePolicy>
#include <QScreen>
#include <QSpinBox>
#include <QStyle>
#include <QToolButton>
#include <QTimer>
#include <QVariant>
#include <QVBoxLayout>
#include <QWheelEvent>

#include <cstdint>
#include <functional>
#include <limits>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace cakery {

namespace {

const char* kThumbnailExtensions[] = {".png", ".jpg", ".jpeg", ".bmp", ".tga", ".gif", ".webp"};

bool IsAssetImage(const QString& path)
{
    const int dot = path.lastIndexOf(QLatin1Char('.'));
    if (dot < 0) {
        return false;
    }
    const QString suffix = path.mid(dot).toLower();
    for (const char* extension : kThumbnailExtensions) {
        if (suffix == QLatin1String(extension)) {
            return true;
        }
    }
    return false;
}

std::mutex gThumbnailMutex;
UnorderedMap<QString, QImage> gThumbnailCache;

QPixmap CachedAssetIcon(const QString& path, int size)
{
    if (path.isEmpty()) {
        return {};
    }
    static QHash<QString, QPixmap> cache;
    const QString key = path + QLatin1Char('#') + QString::number(size);
    const auto it = cache.constFind(key);
    if (it != cache.constEnd()) {
        return it.value();
    }
    QPixmap pixmap;
    const QImage image(path);
    if (!image.isNull()) {
        pixmap = QPixmap::fromImage(
            image.scaled(QSize(size, size), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    cache.insert(key, pixmap);
    return pixmap;
}

QString AssetReferenceTargetType(const String& typeName)
{
    for (const StringView prefix : {StringView("PPtr<"), StringView("AssetHandle<")}) {
        if (typeName.starts_with(prefix) && typeName.back() == '>') {
            return ToQString(typeName.substr(prefix.size(), typeName.size() - prefix.size() - 1));
        }
    }
    return {};
}

bool IsAssetCompatible(const AssetBrowserEntry& asset, const QString& targetType)
{
    const QString assetType = ToQString(asset.type);
    if (targetType == QLatin1String("Sprite") || targetType == QLatin1String("Texture2D")) {
        return assetType == QLatin1String("Texture") || assetType == QLatin1String("Sprite");
    }
    if (targetType == QLatin1String("Mesh") || targetType == QLatin1String("Skeleton") ||
        targetType == QLatin1String("AnimClip")) {
        return assetType == QLatin1String("Mesh");
    }
    if (targetType == QLatin1String("Material")) return assetType == QLatin1String("Material");
    if (targetType == QLatin1String("Anim2DClip")) return assetType == QLatin1String("Anim2DClip");
    if (targetType == QLatin1String("AnimatorController")) return assetType == QLatin1String("AnimatorController");
    if (targetType == QLatin1String("Tileset")) return assetType == QLatin1String("Tileset");
    return targetType.isEmpty() || assetType == targetType;
}

UInt64 ResolveAssetSubObjectId(const QString& assetPath, const QString& targetType)
{
    if (targetType != QLatin1String("Sprite") || assetPath.isEmpty()) {
        return 0;
    }
    QFile metaFile(assetPath + QStringLiteral(".meta"));
    if (!metaFile.open(QIODevice::ReadOnly)) {
        return 1;
    }
    const QJsonDocument doc = QJsonDocument::fromJson(metaFile.readAll());
    if (!doc.isObject()) {
        return 1;
    }
    const QJsonArray sprites = doc.object().value(QStringLiteral("sprites")).toArray();
    if (!sprites.isEmpty()) {
        const QJsonValue first = sprites.first();
        if (first.isObject()) {
            const double localId = first.toObject().value(QStringLiteral("local_id")).toDouble(1.0);
            if (localId >= 1.0) {
                return static_cast<UInt64>(localId);
            }
        }
    }
    return 1;
}

class AssetReferenceField final : public QToolButton {
public:
    explicit AssetReferenceField(QWidget* parent = nullptr) : QToolButton(parent) {
        setObjectName(QStringLiteral("inspectorAssetReference"));
        setAcceptDrops(true);
        setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        setIconSize(QSize(20, 20));
        setMinimumWidth(0);
        setMinimumHeight(28);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    }

    std::function<void(UInt64, const QString&)> assigned;

protected:
    QSize sizeHint() const override { return QSize(120, 28); }
    QSize minimumSizeHint() const override { return QSize(48, 28); }

    void paintEvent(QPaintEvent*) override {
        QStylePainter painter(this);
        QStyleOptionToolButton option;
        initStyleOption(&option);
        option.text.clear();
        option.icon = QIcon();
        painter.drawComplexControl(QStyle::CC_ToolButton, option);
        QRect content = rect().adjusted(7, 3, -7, -3);
        painter.setClipRect(content);
        if (!icon().isNull()) {
            const int extent = qMin(iconSize().height(), content.height());
            const QRect iconRect(content.left(), content.center().y() - extent / 2, extent, extent);
            icon().paint(&painter, iconRect, Qt::AlignCenter,
                         isEnabled() ? QIcon::Normal : QIcon::Disabled);
            content.setLeft(iconRect.right() + 6);
        }
        painter.setPen(palette().color(isEnabled() ? QPalette::Active : QPalette::Disabled,
                                       QPalette::ButtonText));
        painter.drawText(content, Qt::AlignLeft | Qt::AlignVCenter,
                         fontMetrics().elidedText(text(), Qt::ElideMiddle, qMax(0, content.width())));
    }

    void dragEnterEvent(QDragEnterEvent* event) override {
        if (event->mimeData()->hasFormat("application/x-cakery-asset")) {
            event->acceptProposedAction();
        }
    }

    void dropEvent(QDropEvent* event) override {
        const QList<QByteArray> parts = event->mimeData()
            ->data("application/x-cakery-asset").split('\n');
        if (parts.size() == 2 && assigned) {
            bool ok = false;
            const UInt64 guid = parts[0].toULongLong(&ok);
            if (ok) {
                assigned(guid, QString::fromUtf8(parts[1]));
                event->acceptProposedAction();
            }
        }
    }
};

class AssetPickerPopup final : public QFrame {
public:
    AssetPickerPopup(const DynamicArray<AssetBrowserEntry>& assets,
                     const QString& targetType,
                     std::function<void(UInt64, const QString&)> selected)
        : QFrame(nullptr), m_selected(std::move(selected))
    {
        setObjectName(QStringLiteral("inspectorAssetPicker"));
        setProperty("editorWorkspace", true);
        setWindowFlags(Qt::Popup);
        setAttribute(Qt::WA_DeleteOnClose);
        resize(680, 430);
        auto* layout = new QVBoxLayout(this);
        layout->setContentsMargins(8, 8, 8, 8);
        layout->setSpacing(6);
        m_filter = new QLineEdit(this);
        m_filter->setPlaceholderText(targetType.isEmpty()
            ? tr("Search assets")
            : tr("Search %1 assets").arg(targetType));
        m_filter->setClearButtonEnabled(true);
        layout->addWidget(m_filter);
        m_grid = new QListWidget(this);
        m_grid->setViewMode(QListView::IconMode);
        m_grid->setResizeMode(QListView::Adjust);
        m_grid->setMovement(QListView::Static);
        m_grid->setWrapping(true);
        m_grid->setWordWrap(true);
        m_grid->setIconSize(QSize(56, 56));
        m_grid->setGridSize(QSize(120, 100));
        m_grid->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        m_grid->setSpacing(4);
        layout->addWidget(m_grid, 1);

        addItem(tr("None"), 0, QString());
        for (const auto& asset : assets) {
            if (!IsAssetCompatible(asset, targetType)) {
                continue;
            }
            addItem(ToQString(asset.name), asset.uuid, ToQString(asset.path));
        }
        connect(m_filter, &QLineEdit::textChanged, this, [this](const QString& filter) {
            for (int i = 0; i < m_grid->count(); ++i) {
                auto* item = m_grid->item(i);
                item->setHidden(!filter.isEmpty() && !item->text().contains(filter, Qt::CaseInsensitive));
            }
        });
        connect(m_grid, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
            if (!item) return;
            const UInt64 assetId = item->data(Qt::UserRole).toULongLong();
            const QString assetPath = item->data(Qt::UserRole + 1).toString();
            const auto selected = m_selected;
            close();
            QTimer::singleShot(0, [selected, assetId, assetPath]() {
                selected(assetId, assetPath);
            });
        });
        startThumbnailLoading();
    }

private:
    void addItem(const QString& name, UInt64 id, const QString& path) {
        auto* item = new QListWidgetItem(name, m_grid);
        item->setTextAlignment(Qt::AlignHCenter);
        item->setToolTip(path.isEmpty() ? name : name + QLatin1Char('\n') + path);
        item->setData(Qt::UserRole, QVariant::fromValue<qulonglong>(id));
        item->setData(Qt::UserRole + 1, path);
    }

    void startThumbnailLoading() {
        DynamicArray<QString> paths;
        paths.reserve(static_cast<Size_t>(m_grid->count()));
        for (int i = 1; i < m_grid->count(); ++i) {
            const QString path = m_grid->item(i)->data(Qt::UserRole + 1).toString();
            if (!path.isEmpty() && IsAssetImage(path)) {
                paths.push_back(path);
            }
        }
        if (paths.empty()) {
            return;
        }
        QPointer<AssetPickerPopup> owner = this;
        std::thread([owner, paths = std::move(paths)]() {
            for (const QString& path : paths) {
                QImage thumb;
                {
                    std::lock_guard<std::mutex> lock(gThumbnailMutex);
                    const auto cached = gThumbnailCache.find(path);
                    if (cached != gThumbnailCache.end()) {
                        thumb = cached->second;
                    }
                }
                if (thumb.isNull()) {
                    QImage image(path);
                    if (image.isNull()) {
                        continue;
                    }
                    thumb = image.scaled(QSize(56, 56), Qt::KeepAspectRatio, Qt::SmoothTransformation);
                    std::lock_guard<std::mutex> lock(gThumbnailMutex);
                    gThumbnailCache[path] = thumb;
                }
                if (!owner) {
                    break;
                }
                const QImage copy = thumb;
                QMetaObject::invokeMethod(QCoreApplication::instance(), [owner, path, copy]() {
                    AssetPickerPopup* popup = owner.data();
                    if (!popup) {
                        return;
                    }
                    for (int i = 0; i < popup->m_grid->count(); ++i) {
                        auto* item = popup->m_grid->item(i);
                        if (item->data(Qt::UserRole + 1).toString() == path) {
                            item->setIcon(QIcon(QPixmap::fromImage(copy)));
                            break;
                        }
                    }
                }, Qt::QueuedConnection);
            }
        }).detach();
    }

    QLineEdit* m_filter = nullptr;
    QListWidget* m_grid = nullptr;
    std::function<void(UInt64, const QString&)> m_selected;
};

class NumericScrubFilter final : public QObject {
public:
    NumericScrubFilter(std::function<double()> readValue, std::function<void(double)> setValue,
                       std::function<void()> commit, EditorJsonWidget* owner, QObject* parent)
        : QObject(parent), m_readValue(std::move(readValue)), m_setValue(std::move(setValue)),
          m_commit(std::move(commit)), m_owner(owner) {}

protected:
    bool eventFilter(QObject* watched, QEvent* event) override {
        switch (event->type()) {
        case QEvent::ShortcutOverride:
            if (m_pressed) {
                event->accept();
                return true;
            }
            return false;
        case QEvent::MouseButtonPress: {
            auto* mouse = static_cast<QMouseEvent*>(event);
            if (mouse->button() != Qt::LeftButton) return false;
            m_pressed = true;
            m_dragging = false;
            m_startPosition = mouse->globalPosition();
            m_lastPosition = m_startPosition;
            m_startValue = m_readValue();
            m_dragValue = m_startValue;
            static_cast<QWidget*>(watched)->setFocus(Qt::MouseFocusReason);
            return true;
        }
        case QEvent::MouseMove: {
            if (!m_pressed) return false;
            auto* mouse = static_cast<QMouseEvent*>(event);
            const double offset = mouse->globalPosition().x() - m_startPosition.x();
            if (!m_dragging && qAbs(offset) < 3.0) return true;
            if (!m_dragging) {
                m_dragging = true;
                m_owner->beginInteractiveEdit();
            }
            double step = qMax(qAbs(m_startValue) * 0.01, 0.01);
            if (mouse->modifiers().testFlag(Qt::ShiftModifier)) step *= 0.1;
            if (mouse->modifiers().testFlag(Qt::ControlModifier)) step *= 10.0;
            const double previous = m_readValue();
            m_dragValue += (mouse->globalPosition().x() - m_lastPosition.x()) * step;
            m_lastPosition = mouse->globalPosition();
            m_setValue(m_dragValue);
            if (m_readValue() != previous) m_commit();
            return true;
        }
        case QEvent::MouseButtonRelease: {
            auto* mouse = static_cast<QMouseEvent*>(event);
            if (!m_pressed || mouse->button() != Qt::LeftButton) return false;
            m_pressed = false;
            if (m_dragging) {
                m_dragging = false;
                m_owner->endInteractiveEdit();
            }
            return true;
        }
        case QEvent::KeyPress: {
            auto* key = static_cast<QKeyEvent*>(event);
            if (key->key() != Qt::Key_Escape || !m_pressed) return false;
            m_pressed = false;
            if (m_dragging) {
                m_setValue(m_startValue);
                m_commit();
                m_dragging = false;
                m_owner->endInteractiveEdit();
            }
            return true;
        }
        case QEvent::UngrabMouse:
        case QEvent::FocusOut:
            m_pressed = false;
            if (m_dragging) {
                m_dragging = false;
                m_owner->endInteractiveEdit();
            }
            return false;
        default:
            return false;
        }
    }

private:
    std::function<double()> m_readValue;
    std::function<void(double)> m_setValue;
    std::function<void()> m_commit;
    EditorJsonWidget* m_owner;
    QPointF m_startPosition;
    QPointF m_lastPosition;
    double m_startValue = 0.0;
    double m_dragValue = 0.0;
    bool m_pressed = false;
    bool m_dragging = false;
};

void InstallNumericScrub(QLabel* label, QDoubleSpinBox* spin, EditorJsonWidget* owner) {
    label->setCursor(Qt::SizeHorCursor);
    label->setFocusPolicy(Qt::ClickFocus);
    label->setToolTip(QObject::tr("Drag to adjust. Shift: fine, Ctrl: coarse. Esc: cancel.\nClick the value to type."));
    label->installEventFilter(new NumericScrubFilter(
        [spin]() { return spin->value(); }, [spin](double value) { spin->setValue(value); },
        [spin]() { emit spin->editingFinished(); }, owner, label));
}

void InstallNumericScrub(QLabel* label, QSpinBox* spin, EditorJsonWidget* owner) {
    label->setCursor(Qt::SizeHorCursor);
    label->setFocusPolicy(Qt::ClickFocus);
    label->setToolTip(QObject::tr("Drag to adjust. Shift: fine, Ctrl: coarse. Esc: cancel."));
    label->installEventFilter(new NumericScrubFilter(
        [spin]() { return static_cast<double>(spin->value()); },
        [spin](double value) { spin->setValue(qRound(value)); },
        [spin]() { emit spin->editingFinished(); }, owner, label));
}

QDoubleSpinBox* MakeDoubleSpinBox(double value) {
    auto* spin = new ScrubDoubleSpinBox();
    spin->setRange(-1000000.0, 1000000.0);
    spin->setDecimals(6);
    spin->setSingleStep(0.1);
    spin->setButtonSymbols(QAbstractSpinBox::NoButtons);
    spin->setValue(value);
    return spin;
}

QLabel* MakeNonEditableLabel(const String& text) {
    auto* label = new QLabel(ToQString(text));
    label->setStyleSheet(QStringLiteral("color: #A0A0A0;"));
    return label;
}

int ChannelByte(double v) {
    int value = static_cast<int>(v * 255.0 + 0.5);
    return value < 0 ? 0 : (value > 255 ? 255 : value);
}

QColor ColorFromArray(const Json& value) {
    if (value.is_array() && value.size() >= 3) {
        return QColor(ChannelByte(value[0].get<double>()), ChannelByte(value[1].get<double>()),
                      ChannelByte(value[2].get<double>()),
                      value.size() >= 4 ? ChannelByte(value[3].get<double>()) : 255);
    }
    return QColor(255, 255, 255);
}

QString SwatchStyle(const QColor& color) {
    return QStringLiteral("background: %1; border: 1px solid palette(midlight); border-radius: 4px;"
                          "min-width: 0; min-height: 0; padding: 0;")
        .arg(color.name());
}

QString TitleCaseKey(const String& key) {
    QString result;
    bool capitalize = true;
    for (char c : key) {
        if (c == '_') {
            result += QLatin1Char(' ');
            capitalize = true;
        } else if (capitalize) {
            result += QChar::fromLatin1(c).toUpper();
            capitalize = false;
        } else {
            result += QChar::fromLatin1(c);
        }
    }
    return result;
}

} // namespace

EditorJsonWidget::EditorJsonWidget(const Json& value, QWidget* parent)
    : QWidget(parent), m_value(value)
{
    if (!m_value.is_object()) {
        m_value = Json::object();
    }
    rebuild();
}

EditorJsonWidget::EditorJsonWidget(const Json& value,
                                   DynamicArray<InspectorFieldMetadata> fields,
                                   std::shared_ptr<const DynamicArray<AssetBrowserEntry>> assets,
                                   QWidget* parent)
    : QWidget(parent), m_value(value), m_fields(std::move(fields)), m_assets(std::move(assets))
{
    if (!m_value.is_object()) {
        m_value = Json::object();
    }
    rebuild();
}

void EditorJsonWidget::setValue(const Json& value) {
    if (value == m_value) {
        return;
    }
    m_value = value;
    rebuild();
}

EditorJsonWidget::~EditorJsonWidget() { endInteractiveEdit(); }

const DynamicArray<AssetBrowserEntry>& EditorJsonWidget::assets() const
{
    static const DynamicArray<AssetBrowserEntry> empty;
    return m_assets ? *m_assets : empty;
}

void EditorJsonWidget::beginInteractiveEdit() {
    if (m_interactiveEdit) return;
    m_interactiveEdit = true;
    emit interactiveEditStarted();
}

void EditorJsonWidget::endInteractiveEdit() {
    if (!m_interactiveEdit) return;
    m_interactiveEdit = false;
    emit interactiveEditFinished();
}

void EditorJsonWidget::rebuild() {
    QLayout* oldLayout = layout();
    if (oldLayout) {
        endInteractiveEdit();
        const auto clear = [this](auto&& self, QLayout* target) -> void {
            while (QLayoutItem* item = target->takeAt(0)) {
                if (auto* widget = item->widget()) {
                    QObject::disconnect(widget, nullptr, this, nullptr);
                    for (QObject* child : widget->findChildren<QObject*>()) {
                        QObject::disconnect(child, nullptr, this, nullptr);
                    }
                    widget->hide();
                    widget->deleteLater();
                } else if (item->layout()) {
                    self(self, item->layout());
                }
                delete item;
            }
        };
        clear(clear, oldLayout);
        delete oldLayout;
    }

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    auto* form = new QFormLayout();
    form->setContentsMargins(0, 0, 0, 0);
    form->setHorizontalSpacing(8);
    form->setVerticalSpacing(4);
    form->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    UnorderedSet<String> rendered;
    for (const auto& metadata : m_fields) {
        if (metadata.name.find('.') != String::npos) {
            continue;
        }
        if (!m_value.contains(metadata.name)) {
            continue;
        }
        rendered.insert(metadata.name);
        if (metadata.hidden) continue;
        buildField(form, metadata.name, metadata.name, m_value.at(metadata.name), &metadata);
    }
    for (auto it = m_value.begin(); it != m_value.end(); ++it) {
        if (rendered.contains(String(it.key()))) {
            continue;
        }
        buildField(form, String(it.key()), String(it.key()), it.value());
    }
    layout->addLayout(form);
}

const InspectorFieldMetadata* EditorJsonWidget::metadataForPath(const String& path) const
{
    for (const auto& metadata : m_fields) {
        if (metadata.name == path) {
            return &metadata;
        }
    }
    return nullptr;
}

void EditorJsonWidget::buildField(QFormLayout* form, const String& key, const String& path,
                                  const Json& value,
                                  const InspectorFieldMetadata* metadata) {
    if (!metadata) {
        metadata = metadataForPath(path);
    }
    if (metadata && metadata->hidden) return;
    if (value.is_object() && metadata
        && (metadata->kind == InspectorFieldKind::Vector || metadata->kind == InspectorFieldKind::Color)) {
        auto* label = new QLabel(TitleCaseKey(key));
        label->setObjectName(QStringLiteral("inspectorFieldLabel"));
        label->setToolTip(ToQString(metadata->tooltip));
        auto* field = metadata->kind == InspectorFieldKind::Color
            ? buildColorField(path, value) : buildVectorField(path, value);
        field->setEnabled(!metadata->readOnly);
        form->addRow(label, field);
        return;
    }
    if (metadata && metadata->kind == InspectorFieldKind::AssetHandle) {
        QLabel* label = new QLabel(TitleCaseKey(key));
        label->setObjectName(QStringLiteral("inspectorFieldLabel"));
        label->setMinimumWidth(76);
        if (!metadata->tooltip.empty()) {
            label->setToolTip(ToQString(metadata->tooltip));
        }
        auto* field = buildAssetReferenceField(path, value, *metadata);
        field->setEnabled(!metadata->readOnly);
        form->addRow(label, field);
        return;
    }
    if (value.is_object()) {
        auto* group = new QGroupBox(TitleCaseKey(key));
        group->setObjectName(QStringLiteral("inspectorNestedGroup"));
        group->setEnabled(!metadata || !metadata->readOnly);
        auto* subForm = new QFormLayout(group);
        subForm->setContentsMargins(6, 16, 6, 6);
        subForm->setHorizontalSpacing(8);
        subForm->setVerticalSpacing(4);
        subForm->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        subForm->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
        for (auto it = value.begin(); it != value.end(); ++it) {
            const String subPath = path + "." + String(it.key());
            buildField(subForm, String(it.key()), subPath, it.value(), metadataForPath(subPath));
        }
        form->addRow(group);
        return;
    }

    QLabel* label = new QLabel(TitleCaseKey(key));
    label->setObjectName(QStringLiteral("inspectorFieldLabel"));
    label->setMinimumWidth(76);
    if (metadata && !metadata->tooltip.empty()) {
        label->setToolTip(ToQString(metadata->tooltip));
    }

    if (metadata && metadata->kind == InspectorFieldKind::Enum && value.is_number_integer()) {
        auto* combo = new ScrubComboBox();
        int current = value.get<int>();
        int currentIndex = -1;
        for (const auto& option : metadata->enumValues) {
            combo->addItem(ToQString(option.name), option.value);
            if (option.value == current) {
                currentIndex = combo->count() - 1;
            }
        }
        if (currentIndex >= 0) {
            combo->setCurrentIndex(currentIndex);
        }
        combo->setEnabled(!metadata->readOnly);
        connect(combo, &QComboBox::currentIndexChanged, this, [this, path, combo](int index) {
            if (index < 0) return;
            valueAt(path) = combo->itemData(index).toInt();
            emit valueChanged();
            emit fieldChanged(ToQString(path));
        });
        form->addRow(label, combo);
        return;
    }

    const bool floatingField = metadata && (metadata->kind == InspectorFieldKind::Float
        || metadata->kind == InspectorFieldKind::Double);
    if ((value.is_number_integer() || value.is_number_unsigned()) && !floatingField) {
        if (key == "layer" || key == "mask") {
            auto* layer = buildLayerField(key, path, value);
            if (metadata && metadata->readOnly) layer->setEnabled(false);
            form->addRow(label, layer);
            return;
        }
        if (key == "id") {
            String text;
            if (value.is_number_unsigned()) {
                text = ToString(value.get<unsigned long long>());
            } else {
                text = ToString(value.get<long long>());
            }
            form->addRow(label, MakeNonEditableLabel(text));
            return;
        }
        if (value.is_number_unsigned()) {
            const unsigned long long number = value.get<unsigned long long>();
            if (number > static_cast<unsigned long long>(std::numeric_limits<int>::max())) {
                form->addRow(label, MakeNonEditableLabel(ToString(number)));
                return;
            }
            auto* spin = new ScrubIntSpinBox();
            spin->setRange(std::numeric_limits<int>::min(), std::numeric_limits<int>::max());
            spin->setValue(static_cast<int>(number));
            if (metadata && metadata->hasRange) {
                spin->setRange(static_cast<int>(metadata->rangeMin), static_cast<int>(metadata->rangeMax));
            }
            if (metadata && metadata->readOnly) spin->setReadOnly(true);
            if (!metadata || !metadata->readOnly) InstallNumericScrub(label, spin, this);
            connect(spin, &QSpinBox::editingFinished, this, [this, path, spin]() {
                if (valueAt(path) == spin->value()) return;
                valueAt(path) = spin->value();
                emit valueChanged();
                emit fieldChanged(ToQString(path));
            });
            form->addRow(label, spin);
            return;
        }
        const long long number = value.get<long long>();
        if (number >= std::numeric_limits<int>::min() && number <= std::numeric_limits<int>::max()) {
            auto* spin = new ScrubIntSpinBox();
            spin->setRange(std::numeric_limits<int>::min(), std::numeric_limits<int>::max());
            spin->setValue(static_cast<int>(number));
            if (metadata && metadata->hasRange) {
                spin->setRange(static_cast<int>(metadata->rangeMin), static_cast<int>(metadata->rangeMax));
            }
            if (metadata && metadata->readOnly) spin->setReadOnly(true);
            if (!metadata || !metadata->readOnly) InstallNumericScrub(label, spin, this);
            connect(spin, &QSpinBox::editingFinished, this, [this, path, spin]() {
                if (valueAt(path) == spin->value()) return;
                valueAt(path) = spin->value();
                emit valueChanged();
                emit fieldChanged(ToQString(path));
            });
            form->addRow(label, spin);
        } else {
            form->addRow(label, MakeNonEditableLabel(ToString(number)));
        }
        return;
    }

    if (value.is_number_float() || (value.is_number() && floatingField)) {
        auto* spin = MakeDoubleSpinBox(value.get<double>());
        if (metadata && metadata->hasRange) {
            spin->setRange(metadata->rangeMin, metadata->rangeMax);
        }
        if (metadata && metadata->readOnly) spin->setReadOnly(true);
        if (!metadata || !metadata->readOnly) InstallNumericScrub(label, spin, this);
        connect(spin, &QDoubleSpinBox::editingFinished, this, [this, path, spin]() {
            if (valueAt(path) == spin->value()) return;
            valueAt(path) = spin->value();
            emit valueChanged();
            emit fieldChanged(ToQString(path));
        });
        form->addRow(label, spin);
        return;
    }

    if (value.is_boolean()) {
        auto* check = buildBoolField(path, value);
        if (metadata && metadata->readOnly) check->setEnabled(false);
        form->addRow(label, check);
        return;
    }

    if (value.is_string()) {
        if (key == "tag") {
            auto* combo = new ScrubComboBox();
            combo->setObjectName(QStringLiteral("inspectorTagField"));
            combo->setEditable(true);
            const QString current = ToQString(value.get<String>());
            for (const dodoe::String& tag : dodoe::TagManager::Self().getTags()) {
                combo->addItem(ToQString(tag));
            }
            if (combo->findText(current) < 0) combo->addItem(current);
            combo->setCurrentText(current);
            if (metadata && metadata->readOnly) combo->setEnabled(false);
            connect(combo, &QComboBox::textActivated, this, [this, path](const QString& text) {
                valueAt(path) = ToDodoeString(text);
                emit valueChanged();
                emit fieldChanged(ToQString(path));
            });
            connect(combo->lineEdit(), &QLineEdit::editingFinished, this, [this, path, combo]() {
                valueAt(path) = ToDodoeString(combo->currentText());
                emit valueChanged();
                emit fieldChanged(ToQString(path));
            });
            form->addRow(label, combo);
            return;
        }
        auto* edit = new QLineEdit(ToQString(value.get<String>()));
        if (metadata && metadata->readOnly) edit->setReadOnly(true);
        connect(edit, &QLineEdit::editingFinished, this, [this, path, edit]() {
            valueAt(path) = ToDodoeString(edit->text());
            emit valueChanged();
            emit fieldChanged(ToQString(path));
        });
        form->addRow(label, edit);
        return;
    }

    if (value.is_array()) {
        bool allNumbers = true;
        for (const auto& element : value) {
            if (!element.is_number()) {
                allNumbers = false;
                break;
            }
        }
        if (allNumbers && !value.empty()) {
            const Size_t size = value.size();
            const bool isColor = (size == 3 || size == 4) &&
                ((metadata && metadata->kind == InspectorFieldKind::Color) ||
                 key.find("color") != String::npos || key == "background");
            if (isColor) {
                auto* color = buildColorField(path, value);
                if (metadata && metadata->readOnly) color->setEnabled(false);
                form->addRow(label, color);
            } else {
                auto* vector = buildVectorField(path, value);
                if (metadata && metadata->hasRange) {
                    for (auto* spin : vector->findChildren<QDoubleSpinBox*>()) {
                        spin->setRange(metadata->rangeMin, metadata->rangeMax);
                    }
                }
                if (metadata && metadata->readOnly) vector->setEnabled(false);
                form->addRow(label, vector);
            }
            return;
        }
        form->addRow(label, MakeNonEditableLabel(ToString(value)));
        return;
    }

    form->addRow(label, MakeNonEditableLabel("null"));
}

QWidget* EditorJsonWidget::buildAssetReferenceField(const String& path,
                                                     const Json& value,
                                                     const InspectorFieldMetadata& metadata) {
    auto* container = new QWidget();
    container->setObjectName(QStringLiteral("inspectorAssetReferenceRow"));
    auto* layout = new QHBoxLayout(container);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(4);
    auto* field = new AssetReferenceField(container);
    auto* clear = new QToolButton(container);
    clear->setObjectName(QStringLiteral("inspectorAssetReferenceClear"));
    clear->setIcon(style()->standardIcon(QStyle::SP_DialogCloseButton));
    clear->setToolTip(tr("Clear reference"));
    clear->setFixedSize(22, 22);
    layout->addWidget(field, 1);
    layout->addWidget(clear);
    UInt64 guid = 0;
    QString storedPath;
    if (value.is_object()) {
        if (value.contains("asset_id") && value["asset_id"].is_number_unsigned()) {
            guid = value["asset_id"].get<UInt64>();
        } else if (value.contains("file_id") && value["file_id"].is_object()) {
            const auto& fileId = value["file_id"];
            if (fileId.contains("file_uuid") && fileId["file_uuid"].is_number_unsigned()) {
                guid = fileId["file_uuid"].get<UInt64>();
            }
            if (fileId.contains("path") && fileId["path"].is_string()) {
                storedPath = ToQString(fileId["path"].get<String>());
            }
        }
        if (storedPath.isEmpty() && value.contains("legacy_path") && value["legacy_path"].is_string()) {
            storedPath = ToQString(value["legacy_path"].get<String>());
        }
    }

    const AssetBrowserEntry* selected = nullptr;
    for (const auto& asset : assets()) {
        if ((guid != 0 && asset.uuid == guid) ||
            (!storedPath.isEmpty() && ToQString(asset.path).endsWith(storedPath))) {
            selected = &asset;
            break;
        }
    }
    const bool hasStoredReference = guid != 0 || !storedPath.isEmpty();
    const auto setPresentation = [field, clear](const AssetBrowserEntry* asset, bool hasReference) {
        clear->setVisible(asset != nullptr || hasReference);
        if (!asset) {
            field->setIcon(QIcon());
            if (hasReference) {
                field->setText(QObject::tr("Missing"));
                field->setIcon(field->style()->standardIcon(QStyle::SP_MessageBoxWarning));
                field->setToolTip(QObject::tr("Missing asset reference."));
            } else {
                field->setText(QObject::tr("None"));
                field->setToolTip(QString());
            }
            return;
        }
        field->setText(ToQString(asset->name));
        field->setToolTip(QStringLiteral("%1\n%2").arg(ToQString(asset->path),
                                                          ToQString(asset->type)));
        const QPixmap pixmap = CachedAssetIcon(ToQString(asset->path), 24);
        field->setIcon(pixmap.isNull() ? QIcon() : QIcon(pixmap));
    };
    setPresentation(selected, hasStoredReference);

    const QString targetType = AssetReferenceTargetType(metadata.typeName);
    QPointer<EditorJsonWidget> owner(this);
    const auto assign = [owner, path, field, targetType, setPresentation](UInt64 assetId,
                                                                            const QString& assetPath) {
        if (!owner) {
            return;
        }
        const AssetBrowserEntry* asset = nullptr;
        for (const auto& candidate : owner->assets()) {
            if (candidate.uuid == assetId) {
                asset = &candidate;
                break;
            }
        }
        if (assetId == 0 || !asset) {
            owner->valueAt(path) = Json{{"asset_id", 0}, {"sub_object_id", 0}};
            setPresentation(nullptr, false);
        } else if (IsAssetCompatible(*asset, targetType)) {
            const UInt64 subObjectId = ResolveAssetSubObjectId(ToQString(asset->path), targetType);
            owner->valueAt(path) = Json{{"asset_id", assetId}, {"sub_object_id", subObjectId}};
            setPresentation(asset, true);
        } else {
            return;
        }
        emit owner->valueChanged();
        emit owner->fieldChanged(ToQString(path));
    };
    connect(clear, &QToolButton::clicked, this, [assign]() { assign(0, QString()); });
    connect(field, &QToolButton::clicked, this, [this, field, targetType, assign]() {
        auto* picker = new AssetPickerPopup(assets(), targetType, assign);
        QPoint position = field->mapToGlobal(QPoint(0, field->height()));
        if (const auto* screen = field->screen()) {
            const QRect available = screen->availableGeometry().adjusted(8, 8, -8, -8);
            picker->resize(picker->size().boundedTo(available.size()));
            if (position.y() + picker->height() > available.bottom() + 1) {
                position.setY(field->mapToGlobal(QPoint(0, 0)).y() - picker->height());
            }
            position.setX(qBound(available.left(), position.x(), available.right() - picker->width() + 1));
            position.setY(qBound(available.top(), position.y(), available.bottom() - picker->height() + 1));
        }
        picker->move(position);
        picker->show();
    });
    field->assigned = [assign](UInt64 assetId, const QString& assetPath) {
        assign(assetId, assetPath);
    };
    return container;
}
QWidget* EditorJsonWidget::buildVectorField(const String& path, const Json& value) {
    auto* container = new QWidget();
    container->setObjectName(QStringLiteral("inspectorVector"));
    container->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    auto* hbox = new QHBoxLayout(container);
    hbox->setContentsMargins(0, 0, 0, 0);
    hbox->setSpacing(6);
    DynamicArray<QDoubleSpinBox*> spins;
    const auto* metadata = metadataForPath(path);
    const bool integral = metadata && (metadata->typeName.find("Vector2i") != String::npos
        || metadata->typeName.find("Vector3i") != String::npos
        || metadata->typeName.find("Vector4i") != String::npos);
    static constexpr const char* axisNames[] = {"X", "Y", "Z", "W"};
    DynamicArray<String> keys;
    if (value.is_object()) {
        for (const char* key : {"x", "y", "z", "w"}) {
            if (value.contains(key) && value[key].is_number()) keys.emplace_back(key);
        }
    }
    const Size_t count = value.is_object() ? keys.size() : value.size();
    for (Size_t index = 0; index < count; ++index) {
        auto* axis = new QLabel(QString::fromLatin1(axisNames[index < 4 ? index : 3]), container);
        axis->setObjectName(QStringLiteral("inspectorAxisLabel"));
        axis->setProperty("axis", QString::fromLatin1(axisNames[index < 4 ? index : 3]).toLower());
        hbox->addWidget(axis);
        auto* spin = MakeDoubleSpinBox((value.is_object() ? value.at(keys[index]) : value[index]).get<double>());
        if (integral) {
            spin->setDecimals(0);
            spin->setSingleStep(1);
        }
        spin->setMinimumWidth(0);
        InstallNumericScrub(axis, spin, this);
        spins.push_back(spin);
        hbox->addWidget(spin);
    }
    for (Size_t axisIndex = 0; axisIndex < spins.size(); ++axisIndex) {
        auto* spin = spins[axisIndex];
        connect(spin, &QDoubleSpinBox::editingFinished, this, [this, path, spins, axisIndex, keys, integral]() {
            Json array = keys.empty() ? Json::array() : Json::object();
            for (Size_t i = 0; i < spins.size(); ++i) {
                Json number = integral ? Json(static_cast<Int64>(spins[i]->value())) : Json(spins[i]->value());
                if (keys.empty()) array.push_back(number);
                else array[keys[i]] = number;
            }
            if (valueAt(path) == array) return;
            valueAt(path) = array;
            emit valueChanged();
            emit fieldChanged(ToQString(path + "." + (keys.empty() ? ToString(axisIndex) : keys[axisIndex])));
        });
    }
    return container;
}

QWidget* EditorJsonWidget::buildColorField(const String& path, const Json& value) {
    auto* container = new QWidget();
    container->setObjectName(QStringLiteral("inspectorColorField"));
    auto* hbox = new QHBoxLayout(container);
    hbox->setContentsMargins(4, 2, 4, 2);
    const bool objectValue = value.is_object();
    Json channels = objectValue
        ? Json::array({value.value("r", 0.0), value.value("g", 0.0), value.value("b", 0.0), value.value("a", 1.0)})
        : value;
    auto color = create_ref<QColor>(ColorFromArray(channels));
    auto* swatch = new QPushButton(container);
    swatch->setObjectName(QStringLiteral("inspectorColorSwatch"));
    swatch->setFixedSize(32, 22);
    swatch->setToolTip(tr("Select Color"));
    swatch->setCursor(Qt::PointingHandCursor);
    swatch->setStyleSheet(SwatchStyle(*color));
    hbox->addWidget(swatch);
    hbox->addStretch();
    const bool hasAlpha = objectValue ? value.contains("a") : value.size() >= 4;
    connect(swatch, &QPushButton::clicked, this, [this, path, swatch, color, hasAlpha, objectValue](bool) {
        selectEditorColor(*color, swatch, tr("Select Color"),
            [this, path, swatch, color, hasAlpha, objectValue](const QColor& picked) {
                if (!picked.isValid()) return;
                *color = picked;
                swatch->setStyleSheet(SwatchStyle(*color));
                Json array = objectValue
                    ? Json{{"r", picked.redF()}, {"g", picked.greenF()}, {"b", picked.blueF()}}
                    : Json::array({picked.redF(), picked.greenF(), picked.blueF()});
                if (hasAlpha) {
                    if (objectValue) array["a"] = picked.alphaF();
                    else array.push_back(picked.alphaF());
                }
                valueAt(path) = array;
                emit valueChanged();
                emit fieldChanged(ToQString(path));
            }, hasAlpha);
    });
    return container;
}

QWidget* EditorJsonWidget::buildBoolField(const String& path, const Json& value) {
    auto* container = new QWidget();
    container->setObjectName(QStringLiteral("inspectorBoolField"));
    container->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    container->setMinimumHeight(22);
    auto* hbox = new QHBoxLayout(container);
    hbox->setContentsMargins(6, 1, 6, 1);
    hbox->setSpacing(6);
    auto* check = new QCheckBox(container);
    check->setCursor(Qt::PointingHandCursor);
    check->setMinimumHeight(20);
    check->setText(value.get<bool>() ? QObject::tr("On") : QObject::tr("Off"));
    check->setChecked(value.get<bool>());
    hbox->addWidget(check);
    hbox->addStretch();
    connect(check, &QCheckBox::toggled, this, [this, path, check](bool on) {
        check->setText(on ? QObject::tr("On") : QObject::tr("Off"));
        valueAt(path) = on;
        emit valueChanged();
        emit fieldChanged(ToQString(path));
    });
    return container;
}

QWidget* EditorJsonWidget::buildLayerField(const String& key, const String& path,
                                           const Json& value) {
    const UInt32 current = value.get<UInt32>();
    if (key == "layer") {
        auto* combo = new ScrubComboBox();
        combo->setObjectName(QStringLiteral("inspectorLayerField"));
        for (int i = 0; i < 32; ++i) {
            combo->addItem(editorLayerName(i), UInt32(1u) << i);
        }
        int selectedIndex = -1;
        for (int i = 0; i < 32; ++i) {
            if ((current & (1u << i)) != 0u) {
                selectedIndex = i;
                break;
            }
        }
        if (selectedIndex >= 0) {
            combo->setCurrentIndex(selectedIndex);
        }
        connect(combo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
                [this, path, combo](int index) {
                    if (index >= 0) {
                        valueAt(path) = combo->itemData(index).toUInt();
                        emit valueChanged();
                        emit fieldChanged(ToQString(path));
                    }
                });
        return combo;
    }

    auto* button = new QToolButton();
    button->setObjectName(QStringLiteral("inspectorMaskField"));
    button->setPopupMode(QToolButton::InstantPopup);
    button->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    button->setCursor(Qt::PointingHandCursor);
    auto* menu = new QMenu(button);
    auto bits = create_ref<UInt32>(current);
    auto actions = create_ref<DynamicArray<QAction*>>();
    const auto updateText = [button, bits, actions]() {
        if (*bits == 0u) {
            button->setText(QObject::tr("Nothing"));
        } else if (*bits == std::numeric_limits<UInt32>::max()) {
            button->setText(QObject::tr("Everything"));
        } else {
            int selected = 0;
            int selectedLayer = 0;
            for (int i = 0; i < static_cast<int>(actions->size()); ++i) {
                if ((*actions)[i]->isChecked()) {
                    ++selected;
                    selectedLayer = i;
                }
            }
            button->setText(selected == 1 ? editorLayerName(selectedLayer)
                                          : QObject::tr("Mixed..."));
        }
    };
    for (int i = 0; i < 32; ++i) {
        QAction* action = menu->addAction(editorLayerName(i));
        action->setCheckable(true);
        action->setChecked((current & (1u << i)) != 0);
        actions->push_back(action);
        connect(action, &QAction::toggled, this, [this, path, bits, actions, updateText, i](bool checked) {
            if (checked) *bits |= (1u << i);
            else *bits &= ~(1u << i);
            updateText();
            valueAt(path) = *bits;
            emit valueChanged();
            emit fieldChanged(ToQString(path));
        });
    }
    button->setMenu(menu);
    updateText();
    return button;
}

Json& EditorJsonWidget::valueAt(const String& path) {
    Json* node = &m_value;
    Size_t start = 0;
    while (start < path.size()) {
        const Size_t dot = path.find('.', start);
        const Size_t end = dot == String::npos ? path.size() : dot;
        const String segment = path.substr(start, end - start);
        node = &(*node)[segment];
        start = end + 1;
    }
    return *node;
}

} // namespace cakery
