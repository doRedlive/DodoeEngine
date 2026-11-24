// do@Redlive

#include "dopch.h"

#include "ProjectPanel.h"

#include "presentation/project/ProjectViewModel.h"
#include "core/application/AssetController.h"
#include "ui/common/EditorWorkspaceContext.h"
#include "ui/common/EditorIcons.h"
#include "ui/common/QtStringInterop.h"
#include "ui/dialogs/TilesetPreviewDialog.h"

#include <QApplication>
#include <QByteArray>
#include <QClipboard>
#include <QComboBox>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFileSystemWatcher>
#include <QIcon>
#include <QImage>
#include <QInputDialog>
#include <QLineEdit>
#include <QListView>
#include <QListWidget>
#include <QLabel>
#include <QMenu>
#include <QMessageBox>
#include <QMimeData>
#include <QPixmap>
#include <QPainter>
#include <QPainterPath>
#include <QPalette>
#include <QPen>
#include <QSplitter>
#include <QFrame>
#include <QDebug>
#include <QDesktopServices>
#include <QDragEnterEvent>
#include <QGuiApplication>
#include <QDragMoveEvent>
#include <QDropEvent>
#include <QUrl>
#include <QTreeWidget>
#include <QScrollArea>
#include <QScrollBar>
#include <QEvent>
#include <QMouseEvent>
#include <QSize>
#include <QHBoxLayout>
#include <QAbstractItemView>
#include <QTimer>
#include <QVBoxLayout>
#include <QShortcut>
#include <QKeySequence>
#include <QToolButton>
#include <QSignalBlocker>
#include <QTreeWidgetItemIterator>
#include <QCollator>
#include <algorithm>

#include <filesystem>
#include <functional>
#include <system_error>
#include <utility>

namespace cakery {

namespace {

FsPath toFsPath(const QString& path)
{
    return FsPath(path.toStdU16String());
}

void DrawTreeBranchIndicator(const QTreeWidget* tree, QPainter* painter, const QRect& rect,
                             const QModelIndex& index)
{
    painter->save();
    painter->fillRect(rect, tree->palette().color(QPalette::Base));
    if (!tree->model()->hasChildren(index)) {
        painter->restore();
        return;
    }

    const int centerX = rect.right() - tree->indentation() / 2;
    const int centerY = rect.center().y();
    QPainterPath path;
    if (tree->isExpanded(index)) {
        path.moveTo(centerX - 4, centerY - 2);
        path.lineTo(centerX, centerY + 2);
        path.lineTo(centerX + 4, centerY - 2);
    } else {
        path.moveTo(centerX - 2, centerY - 4);
        path.lineTo(centerX + 2, centerY);
        path.lineTo(centerX - 2, centerY + 4);
    }
    painter->setRenderHint(QPainter::Antialiasing);
    painter->setPen(QPen(tree->palette().color(QPalette::Text), 1.5,
                         Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter->drawPath(path);
    painter->restore();
}

class AssetTreeWidget final : public QTreeWidget {
public:
    using QTreeWidget::QTreeWidget;

    std::function<void(const QStringList& paths, const QStringList& externalFiles,
                       const QString& targetDir)> dropHandler;

protected:
    void drawBranches(QPainter* painter, const QRect& rect, const QModelIndex& index) const override {
        DrawTreeBranchIndicator(this, painter, rect, index);
    }

    QStringList mimeTypes() const override {
        return {QStringLiteral("application/x-cakery-asset"), QStringLiteral("text/uri-list")};
    }

    QMimeData* mimeData(const QList<QTreeWidgetItem*>& items) const override {
        auto* data = new QMimeData();
        QStringList entries;
        QList<QUrl> urls;
        for (const QTreeWidgetItem* item : items) {
            if (item->data(0, Qt::UserRole + 1).toBool()) {
                continue;
            }
            const QString path = item->data(0, Qt::UserRole).toString();
            const QString guid = item->data(0, Qt::UserRole + 3).toString();
            if (path.isEmpty()) {
                continue;
            }
            urls.append(QUrl::fromLocalFile(path));
            entries << (guid.isEmpty() ? QStringLiteral("0") : guid) << path;
        }
        if (!entries.isEmpty()) {
            data->setData("application/x-cakery-asset", entries.join('\n').toUtf8());
        }
        if (!urls.isEmpty()) {
            data->setUrls(urls);
            data->setText(urls.first().toLocalFile());
        }
        return data;
    }

    void dragEnterEvent(QDragEnterEvent* event) override {
        if (IsAssetDrag(event->mimeData())) {
            event->acceptProposedAction();
            return;
        }
        QTreeWidget::dragEnterEvent(event);
    }

    void dragMoveEvent(QDragMoveEvent* event) override {
        if (IsAssetDrag(event->mimeData())) {
            event->acceptProposedAction();
            return;
        }
        QTreeWidget::dragMoveEvent(event);
    }

    void dropEvent(QDropEvent* event) override {
        const QMimeData* mime = event->mimeData();
        if (!IsAssetDrag(mime)) {
            QTreeWidget::dropEvent(event);
            return;
        }
        QString targetDir;
        if (QTreeWidgetItem* item = itemAt(event->position().toPoint())) {
            const QString path = item->data(0, Qt::UserRole).toString();
            if (item->data(0, Qt::UserRole + 1).toBool()) {
                targetDir = path;
            } else if (!path.isEmpty()) {
                targetDir = QFileInfo(path).absolutePath();
            }
        }
        if (targetDir.isEmpty() && topLevelItemCount() > 0) {
            targetDir = topLevelItem(0)->data(0, Qt::UserRole).toString();
        }
        QStringList paths;
        QStringList externalFiles;
        if (mime->hasFormat(QStringLiteral("application/x-cakery-asset"))) {
            const QList<QByteArray> parts = mime->data(
                QStringLiteral("application/x-cakery-asset")).split('\n');
            for (int i = 1; i < parts.size(); i += 2) {
                const QString path = QString::fromUtf8(parts[i]);
                if (!path.isEmpty()) {
                    paths.append(path);
                }
            }
        } else {
            for (const QUrl& url : mime->urls()) {
                if (url.isLocalFile()) {
                    externalFiles.append(url.toLocalFile());
                }
            }
        }
        if (!targetDir.isEmpty() && dropHandler) {
            dropHandler(paths, externalFiles, targetDir);
        }
        event->acceptProposedAction();
    }

private:
    static bool IsAssetDrag(const QMimeData* mime) {
        return mime->hasFormat(QStringLiteral("application/x-cakery-asset")) || mime->hasUrls();
    }
};

class AssetGridWidget final : public QListWidget {
public:
    using QListWidget::QListWidget;

    std::function<void(const QStringList& paths, const QStringList& externalFiles,
                       const QString& targetDir)> dropHandler;

protected:
    QStringList mimeTypes() const override {
        return {QStringLiteral("application/x-cakery-asset"), QStringLiteral("text/uri-list")};
    }

    QMimeData* mimeData(const QList<QListWidgetItem*>& items) const override {
        auto* data = new QMimeData();
        QStringList entries;
        QList<QUrl> urls;
        for (const QListWidgetItem* item : items) {
            const QString path = item->data(Qt::UserRole).toString();
            const QString guid = item->data(Qt::UserRole + 1).toString();
            if (path.isEmpty() || QFileInfo(path).isDir()) {
                continue;
            }
            urls.append(QUrl::fromLocalFile(path));
            entries << (guid.isEmpty() ? QStringLiteral("0") : guid) << path;
        }
        if (!entries.isEmpty()) {
            data->setData("application/x-cakery-asset", entries.join('\n').toUtf8());
        }
        if (!urls.isEmpty()) {
            data->setUrls(urls);
            data->setText(urls.first().toLocalFile());
        }
        return data;
    }

    void dragEnterEvent(QDragEnterEvent* event) override {
        if (IsAssetDrag(event->mimeData())) {
            event->acceptProposedAction();
            return;
        }
        QListWidget::dragEnterEvent(event);
    }

    void dragMoveEvent(QDragMoveEvent* event) override {
        if (IsAssetDrag(event->mimeData())) {
            event->acceptProposedAction();
            return;
        }
        QListWidget::dragMoveEvent(event);
    }

    void dropEvent(QDropEvent* event) override {
        const QMimeData* mime = event->mimeData();
        if (!IsAssetDrag(mime)) {
            QListWidget::dropEvent(event);
            return;
        }
        QString targetDir;
        if (QListWidgetItem* item = itemAt(event->position().toPoint())) {
            const QString path = item->data(Qt::UserRole).toString();
            if (!path.isEmpty() && QFileInfo(path).isDir()) {
                targetDir = path;
            }
        }
        QStringList paths;
        QStringList externalFiles;
        if (mime->hasFormat(QStringLiteral("application/x-cakery-asset"))) {
            const QList<QByteArray> parts = mime->data(
                QStringLiteral("application/x-cakery-asset")).split('\n');
            for (int i = 1; i < parts.size(); i += 2) {
                const QString path = QString::fromUtf8(parts[i]);
                if (!path.isEmpty() && !QFileInfo(path).isDir()) {
                    paths.append(path);
                }
            }
        } else {
            for (const QUrl& url : mime->urls()) {
                if (url.isLocalFile()) {
                    externalFiles.append(url.toLocalFile());
                }
            }
        }
        if (dropHandler) {
            dropHandler(paths, externalFiles, targetDir);
        }
        event->acceptProposedAction();
    }

private:
    static bool IsAssetDrag(const QMimeData* mime) {
        return mime->hasFormat(QStringLiteral("application/x-cakery-asset")) || mime->hasUrls();
    }
};

class PreviewScrollArea final : public QScrollArea {
public:
    explicit PreviewScrollArea(QWidget* parent = nullptr)
        : QScrollArea(parent)
    {
        setObjectName(QStringLiteral("projectPreviewScroll"));
        setWidgetResizable(false);
        setAlignment(Qt::AlignCenter);
        setFrameShape(QFrame::StyledPanel);
        setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        viewport()->setCursor(Qt::OpenHandCursor);
        viewport()->installEventFilter(this);
    }

    void setWidget(QWidget* widget)
    {
        if (widget) {
            widget->installEventFilter(this);
        }
        QScrollArea::setWidget(widget);
    }

protected:
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        if (watched != viewport() && watched != widget()) {
            return QScrollArea::eventFilter(watched, event);
        }
        if (event->type() == QEvent::MouseButtonPress) {
            auto* mouseEvent = static_cast<QMouseEvent*>(event);
            if (mouseEvent->button() == Qt::LeftButton || mouseEvent->button() == Qt::MiddleButton) {
                m_panning = true;
                m_lastPosition = mouseEvent->position().toPoint();
                viewport()->setCursor(Qt::ClosedHandCursor);
                return true;
            }
        } else if (event->type() == QEvent::MouseMove && m_panning) {
            auto* mouseEvent = static_cast<QMouseEvent*>(event);
            const QPoint current = mouseEvent->position().toPoint();
            const QPoint delta = current - m_lastPosition;
            m_lastPosition = current;
            horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
            verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
            return true;
        } else if (event->type() == QEvent::MouseButtonRelease) {
            auto* mouseEvent = static_cast<QMouseEvent*>(event);
            if (m_panning && (mouseEvent->button() == Qt::LeftButton ||
                              mouseEvent->button() == Qt::MiddleButton)) {
                m_panning = false;
                viewport()->setCursor(Qt::OpenHandCursor);
                return true;
            }
        }
        return QScrollArea::eventFilter(watched, event);
    }

    void mousePressEvent(QMouseEvent* event) override
    {
        if (event->button() == Qt::LeftButton || event->button() == Qt::MiddleButton) {
            m_panning = true;
            m_lastPosition = event->position().toPoint();
            viewport()->setCursor(Qt::ClosedHandCursor);
            event->accept();
            return;
        }
        QScrollArea::mousePressEvent(event);
    }

    void mouseMoveEvent(QMouseEvent* event) override
    {
        if (m_panning) {
            const QPoint current = event->position().toPoint();
            const QPoint delta = current - m_lastPosition;
            m_lastPosition = current;
            horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
            verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
            event->accept();
            return;
        }
        QScrollArea::mouseMoveEvent(event);
    }

    void mouseReleaseEvent(QMouseEvent* event) override
    {
        if (m_panning && (event->button() == Qt::LeftButton || event->button() == Qt::MiddleButton)) {
            m_panning = false;
            viewport()->setCursor(Qt::OpenHandCursor);
            event->accept();
            return;
        }
        QScrollArea::mouseReleaseEvent(event);
    }

private:
    bool m_panning = false;
    QPoint m_lastPosition;
};

bool GetIsImageAsset(const String& type, const FsPath& path)
{
    if (type == "Texture" || type == "Sprite") {
        return true;
    }
    const QString ext = ToQString(path.extension().string()).toLower();
    static const QStringList kImageExtensions = {
        QStringLiteral(".png"), QStringLiteral(".jpg"), QStringLiteral(".jpeg"),
        QStringLiteral(".bmp"), QStringLiteral(".gif"), QStringLiteral(".tga"),
        QStringLiteral(".psd"), QStringLiteral(".hdr")
    };
    return kImageExtensions.contains(ext);
}

DynamicArray<String> ToPaths(const QStringList& paths)
{
    DynamicArray<String> converted;
    converted.reserve(static_cast<Size_t>(paths.size()));
    for (const QString& path : paths) {
        converted.push_back(ToDodoeString(path));
    }
    return converted;
}

} // namespace

ProjectPanel::ProjectPanel(EditorWorkspaceContext& context, QWidget* parent)
    : QWidget(parent),
      m_viewModel(create_scope<ProjectViewModel>(context.assets(), context.events())),
      m_context(context)
{
    setObjectName(QStringLiteral("projectPanel"));
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(10, 10, 10, 8);
    layout->setSpacing(8);

    m_filter = new QLineEdit(this);
    m_filter->setObjectName(QStringLiteral("projectSearch"));
    m_filter->setPlaceholderText(tr("Search all assets..."));
    m_filter->setClearButtonEnabled(true);
    m_typeFilter = new QComboBox(this);
    m_typeFilter->setObjectName(QStringLiteral("projectTypeFilter"));
    m_typeFilter->setMinimumContentsLength(8);
    m_typeFilter->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_typeFilter->addItem(tr("All asset types"));
    auto* filterRow = new QWidget(this);
    auto* filterLayout = new QHBoxLayout(filterRow);
    filterLayout->setContentsMargins(0, 0, 0, 0);
    filterLayout->setSpacing(6);
    layout->addWidget(m_filter);
    filterLayout->addWidget(m_typeFilter, 1);
    auto* createButton = new QToolButton(this);
    createButton->setIcon(editorThemedIcon(QStringLiteral("plus.svg")));
    createButton->setToolTip(tr("Create asset"));
    createButton->setPopupMode(QToolButton::InstantPopup);
    auto* createMenu = new QMenu(createButton);
    createMenu->addAction(tr("Folder"), this, &ProjectPanel::onNewFolder);
    createMenu->addAction(tr("Scene"), this, &ProjectPanel::onNewScene);
    createMenu->addAction(tr("C# Script"), this, &ProjectPanel::onCreateScript);
    createMenu->addSeparator();
    createMenu->addAction(tr("Import Asset..."), this, &ProjectPanel::onImportAsset);
    createButton->setMenu(createMenu);
    filterLayout->addWidget(createButton);
    auto* listMode = new QToolButton(this);
    listMode->setIcon(editorThemedIcon(QStringLiteral("list.svg")));
    listMode->setToolTip(tr("Switch between thumbnails and list"));
    listMode->setCheckable(true);
    connect(listMode, &QToolButton::toggled, this, &ProjectPanel::setListMode);
    filterLayout->addWidget(listMode);
    layout->addWidget(filterRow);

    m_tree = new AssetTreeWidget(this);
    m_tree->setObjectName(QStringLiteral("projectFolderTree"));
    m_tree->setEditTriggers(QAbstractItemView::EditKeyPressed);
    m_tree->setExpandsOnDoubleClick(true);
    m_tree->setUniformRowHeights(true);
    m_tree->setHeaderHidden(true);
    m_tree->setIconSize(QSize(16, 16));
    m_tree->setIndentation(16);
    m_tree->setContextMenuPolicy(Qt::CustomContextMenu);
    m_tree->setDragEnabled(true);
    m_tree->setAcceptDrops(true);
    m_tree->setDropIndicatorShown(true);
    m_tree->setDragDropMode(QAbstractItemView::DragDrop);
    m_tree->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_tree->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_tree->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_tree->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_tree->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_tree->setFocusPolicy(Qt::StrongFocus);
    static_cast<AssetTreeWidget*>(m_tree)->dropHandler =
        [this](const QStringList& paths, const QStringList& externalFiles, const QString& targetDir) {
            handleAssetDrop(paths, externalFiles, targetDir);
        };
    m_assetGrid = new AssetGridWidget(this);
    m_assetGrid->setObjectName(QStringLiteral("projectAssetGrid"));
    m_assetGrid->setViewMode(QListView::IconMode);
    m_assetGrid->setResizeMode(QListView::Adjust);
    m_assetGrid->setMovement(QListView::Static);
    m_assetGrid->setWrapping(true);
    m_assetGrid->setWordWrap(true);
    m_assetGrid->setIconSize(QSize(72, 72));
    m_assetGrid->setGridSize(QSize(104, 110));
    m_assetGrid->setSpacing(6);
    m_assetGrid->setDragEnabled(true);
    m_assetGrid->setAcceptDrops(true);
    m_assetGrid->setDragDropMode(QAbstractItemView::DragDrop);
    m_assetGrid->setContextMenuPolicy(Qt::CustomContextMenu);
    m_assetGrid->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_assetGrid->setEditTriggers(QAbstractItemView::EditKeyPressed);
    m_assetGrid->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_assetGrid->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    static_cast<AssetGridWidget*>(m_assetGrid)->dropHandler =
        [this](const QStringList& paths, const QStringList& externalFiles, const QString& targetDir) {
            handleAssetDrop(paths, externalFiles, targetDir);
        };

    auto* browser = new QWidget(this);
    auto* browserLayout = new QVBoxLayout(browser);
    browserLayout->setContentsMargins(0, 0, 0, 0);
    browserLayout->setSpacing(6);
    auto* navigation = new QHBoxLayout();
    navigation->setSpacing(4);
    m_backButton = new QToolButton(browser);
    m_backButton->setIcon(editorThemedIcon(QStringLiteral("arrow-left.svg")));
    m_backButton->setToolTip(tr("Back (Alt+Left)"));
    m_upButton = new QToolButton(browser);
    m_upButton->setIcon(editorThemedIcon(QStringLiteral("arrow-up.svg")));
    m_upButton->setToolTip(tr("Parent folder (Alt+Up)"));
    m_breadcrumb = new QLabel(browser);
    m_breadcrumb->setObjectName(QStringLiteral("projectBreadcrumb"));
    m_breadcrumb->setTextFormat(Qt::PlainText);
    m_breadcrumb->setMinimumWidth(0);
    m_breadcrumb->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    navigation->addWidget(m_backButton);
    navigation->addWidget(m_upButton);
    navigation->addWidget(m_breadcrumb, 1);
    browserLayout->addLayout(navigation);
    browserLayout->addWidget(m_assetGrid, 1);
    m_itemCount = new QLabel(browser);
    m_itemCount->setObjectName(QStringLiteral("projectItemCount"));
    browserLayout->addWidget(m_itemCount);
    connect(m_backButton, &QToolButton::clicked, this, [this]() {
        if (m_navigationIndex > 0) navigateTo(toFsPath(m_navigationHistory[--m_navigationIndex]), false);
    });
    connect(m_upButton, &QToolButton::clicked, this, [this]() { navigateTo(m_gridDirectory.parent_path()); });
    auto* backShortcut = new QShortcut(QKeySequence(Qt::ALT | Qt::Key_Left), this);
    backShortcut->setContext(Qt::WidgetWithChildrenShortcut);
    connect(backShortcut, &QShortcut::activated, m_backButton, &QToolButton::click);
    auto* upShortcut = new QShortcut(QKeySequence(Qt::ALT | Qt::Key_Up), this);
    upShortcut->setContext(Qt::WidgetWithChildrenShortcut);
    connect(upShortcut, &QShortcut::activated, m_upButton, &QToolButton::click);

    auto* contentSplitter = new QSplitter(Qt::Vertical, this);
    contentSplitter->setObjectName(QStringLiteral("projectContentSplitter"));
    contentSplitter->setHandleWidth(5);
    contentSplitter->addWidget(m_tree);
    contentSplitter->addWidget(browser);
    contentSplitter->setChildrenCollapsible(false);
    contentSplitter->setStretchFactor(0, 0);
    contentSplitter->setStretchFactor(1, 1);
    contentSplitter->setSizes(QList<int>{180, 420});
    layout->addWidget(contentSplitter, 1);
    m_watcher = new QFileSystemWatcher(this);
    connect(m_watcher, &QFileSystemWatcher::directoryChanged, this, [this](const QString&) {
        if (m_refreshPending) return;
        m_refreshPending = true;
        QTimer::singleShot(150, this, [this]() {
            m_refreshPending = false;
            refresh();
        });
    });

    connect(m_tree, &QTreeWidget::itemDoubleClicked, this, &ProjectPanel::onDocumentDoubleClicked);
    connect(m_tree, &QTreeWidget::itemClicked, this, [this](QTreeWidgetItem* item, int) {
        if (!item) return;
        const bool single = m_tree->selectedItems().size() == 1;
        const UInt64 guid = item->data(0, Qt::UserRole + 1).toBool()
            ? 0 : item->data(0, Qt::UserRole + 3).toULongLong();
        if (single && guid != 0) m_context.selection().setAsset(guid);
        else m_context.selection().clear();
        emit assetPathSelected(single ? item->data(0, Qt::UserRole).toString() : QString());
    });
    connect(m_assetGrid, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
        if (!item) return;
        const bool single = m_assetGrid->selectedItems().size() == 1;
        const UInt64 guid = item->data(Qt::UserRole + 1).toULongLong();
        if (single && guid != 0) m_context.selection().setAsset(guid);
        else m_context.selection().clear();
        emit assetPathSelected(single ? item->data(Qt::UserRole).toString() : QString());
    });
    connect(m_tree, &QTreeWidget::itemSelectionChanged, this, [this]() {
        if (m_tree->selectedItems().isEmpty()) {
            m_context.selection().clear();
            emit assetPathSelected(QString());
        }
    });
    connect(m_tree, &QTreeWidget::currentItemChanged, this,
            [this](QTreeWidgetItem* current, QTreeWidgetItem*) {
        updatePreview(current);
        if (!current || current->data(0, Qt::UserRole + 1).toBool()) {
            m_context.selection().clear();
            emit assetPathSelected(current ? current->data(0, Qt::UserRole).toString() : QString());
            return;
        }
        const UInt64 guid = current->data(0, Qt::UserRole + 3).toULongLong();
        for (const AssetBrowserEntry& asset : m_viewModel->assets()) {
            if (asset.uuid == guid) {
                m_context.selection().setAsset(asset.uuid);
                return;
            }
        }
        m_context.selection().clear();
        emit assetPathSelected(current->data(0, Qt::UserRole).toString());
    });
    connect(m_assetGrid, &QListWidget::itemSelectionChanged, this, [this]() {
        const auto selected = m_assetGrid->selectedItems();
        if (selected.size() == 1) {
            const UInt64 guid = selected.first()->data(Qt::UserRole + 1).toULongLong();
            if (guid != 0) {
                m_context.selection().setAsset(guid);
                return;
            }
        }
        m_context.selection().clear();
        emit assetPathSelected(selected.size() == 1 ? selected.first()->data(Qt::UserRole).toString() : QString());
    });
    connect(m_assetGrid, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem* item) {
        if (!item) {
            return;
        }
        const QString path = item->data(Qt::UserRole).toString();
        QTimer::singleShot(0, this, [this, path]() { openAssets(QStringList{path}); });
    });
    connect(m_tree, &QTreeWidget::customContextMenuRequested, this, &ProjectPanel::onContextMenu);
    connect(m_assetGrid, &QListWidget::customContextMenuRequested, this, &ProjectPanel::onGridContextMenu);
    connect(m_filter, &QLineEdit::textChanged, this, [this](const QString& text) {
        if (m_tree->topLevelItemCount() > 0) {
            filterTreeItem(m_tree->topLevelItem(0), text);
        }
        populateAssetGrid(m_gridDirectory);
    });
    connect(m_typeFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int) {
        if (m_tree->topLevelItemCount() > 0) {
            filterTreeItem(m_tree->topLevelItem(0), m_filter ? m_filter->text() : QString());
        }
        populateAssetGrid(m_gridDirectory);
    });
    const auto addSelectAllShortcut = [](QWidget* target, auto&& slot) {
        auto* shortcut = new QShortcut(QKeySequence::SelectAll, target);
        shortcut->setContext(Qt::WidgetShortcut);
        QObject::connect(shortcut, &QShortcut::activated, target, slot);
    };
    addSelectAllShortcut(m_tree, &QTreeWidget::selectAll);
    addSelectAllShortcut(m_assetGrid, &QListWidget::selectAll);

    connect(m_tree, &QTreeWidget::itemChanged, this, [this](QTreeWidgetItem* item, int column) {
        if (column == 0) commitRename(item->data(0, Qt::UserRole).toString(), item->text(0));
    });
    connect(m_assetGrid, &QListWidget::itemChanged, this, [this](QListWidgetItem* item) {
        commitRename(item->data(Qt::UserRole).toString(), item->text());
    });
    for (QWidget* target : {static_cast<QWidget*>(m_tree), static_cast<QWidget*>(m_assetGrid)}) {
        const auto paths = [this, target]() {
            return target == m_tree ? selectedTreePaths() : selectedGridPaths();
        };
        const auto bind = [this, target](const QKeySequence& key, auto slot) {
            auto* shortcut = new QShortcut(key, target);
            shortcut->setContext(Qt::WidgetShortcut);
            connect(shortcut, &QShortcut::activated, this, slot);
        };
        bind(QKeySequence::Copy, [this, paths]() { copyAssets(paths()); });
        bind(QKeySequence::Cut, [this, paths]() { cutAssets(paths()); });
        bind(QKeySequence::Paste, [this]() { pasteAssets(); });
        bind(QKeySequence(Qt::CTRL | Qt::Key_D), [this, paths]() { duplicateAssets(paths()); });
        bind(QKeySequence(Qt::Key_Delete), [this, paths]() { deleteAssets(paths()); });
        bind(QKeySequence(Qt::Key_Return), [this, paths]() { openAssets(paths()); });
    }

    m_viewModelSubscription = ScopedConnection(
        m_viewModel->changed, m_viewModel->changed.connect([this]() { onViewModelChanged(); }));
}

ProjectPanel::~ProjectPanel() = default;

void ProjectPanel::refresh()
{
    m_viewModel->refresh();
}

void ProjectPanel::onViewModelChanged()
{
    reloadAssets();
}

void ProjectPanel::reloadAssets()
{
    const QSignalBlocker treeBlocker(m_tree);
    const QStringList selectedAssets = selectedGridPaths();
    const int gridScroll = m_assetGrid->verticalScrollBar()->value();
    QStringList expandedFolders;
    for (QTreeWidgetItemIterator it(m_tree); *it; ++it) {
        if ((*it)->isExpanded()) expandedFolders.append((*it)->data(0, Qt::UserRole).toString());
    }
    m_refreshPending = false;
    m_tree->clear();
    if (m_watcher) {
        const QStringList watched = m_watcher->directories();
        if (!watched.isEmpty()) {
            m_watcher->removePaths(watched);
        }
    }
    if (m_typeFilter) {
        const QString previous = m_typeFilter->currentData().toString();
        m_typeFilter->blockSignals(true);
        m_typeFilter->clear();
        m_typeFilter->addItem(tr("All asset types"), QString());
        for (const String& type : m_viewModel->assetTypes()) {
            m_typeFilter->addItem(ToQString(type), ToQString(type));
        }
        const int previousIndex = m_typeFilter->findData(previous);
        m_typeFilter->setCurrentIndex(previousIndex >= 0 ? previousIndex : 0);
        m_typeFilter->blockSignals(false);
    }

    const FsPath root = m_viewModel->root();
    if (root.empty()) {
        auto* item = new QTreeWidgetItem(m_tree);
        item->setText(0, tr("No project open"));
        m_assetGrid->clear();
        return;
    }

    if (m_watcher) {
        QStringList directories;
        std::error_code watcherEc;
        constexpr Size_t kMaxWatchedDirectories = 2048;
        for (std::filesystem::recursive_directory_iterator it(root, watcherEc), end;
             it != end && directories.size() < kMaxWatchedDirectories; it.increment(watcherEc)) {
            if (!watcherEc && it->is_directory(watcherEc)) {
                directories.push_back(ToQString(it->path().string()));
            }
            watcherEc.clear();
        }
        directories.push_back(ToQString(root.string()));
        const QStringList failed = m_watcher->addPaths(directories);
        if (!failed.isEmpty()) {
            qWarning() << "Cakery: failed to watch" << failed.size() << "asset directories";
        }
    }

    const ProjectTreeNode* tree = m_viewModel->tree();
    if (!tree) {
        return;
    }
    auto* rootItem = new QTreeWidgetItem(m_tree);
    rootItem->setText(0, ToQString(tree->name));
    rootItem->setIcon(0, editorAssetIcon({}, ToQString(tree->path), true));
    rootItem->setData(0, Qt::UserRole, ToQString(tree->path));
    rootItem->setData(0, Qt::UserRole + 1, true);
    addTreeChildren(rootItem, *tree);
    rootItem->setExpanded(true);
    filterTreeItem(rootItem, m_filter ? m_filter->text() : QString());
    const QString rootPath = ToQString(root.string());
    const QString relative = QDir(rootPath).relativeFilePath(ToQString(m_gridDirectory.string()));
    if (m_gridDirectory.empty() || relative == QStringLiteral("..") || relative.startsWith(QStringLiteral("../"))
        || !QFileInfo(ToQString(m_gridDirectory.string())).isDir()) {
        m_navigationHistory.clear();
        m_navigationIndex = -1;
        navigateTo(root, true, false);
    } else {
        navigateTo(m_gridDirectory, false, false);
    }
    for (QTreeWidgetItemIterator it(m_tree); *it; ++it) {
        if (expandedFolders.contains((*it)->data(0, Qt::UserRole).toString())) (*it)->setExpanded(true);
    }
    const QSignalBlocker gridBlocker(m_assetGrid);
    for (int i = 0; i < m_assetGrid->count(); ++i) {
        auto* item = m_assetGrid->item(i);
        item->setSelected(!item->isHidden() && selectedAssets.contains(item->data(Qt::UserRole).toString()));
    }
    m_assetGrid->verticalScrollBar()->setValue(gridScroll);
}

void ProjectPanel::addTreeChildren(QTreeWidgetItem* parentItem, const ProjectTreeNode& node)
{
    for (const ProjectTreeNode& child : node.children) {
        if (!child.isDirectory) continue;
        auto* item = new QTreeWidgetItem(parentItem);
        item->setText(0, ToQString(child.name));
        item->setData(0, Qt::UserRole, ToQString(child.path));
        item->setData(0, Qt::UserRole + 1, child.isDirectory);
        if (canRename(ToQString(child.path))) item->setFlags(item->flags() | Qt::ItemIsEditable);
        item->setIcon(0, editorAssetIcon({}, ToQString(child.path), true));
        item->setToolTip(0, ToQString(child.path));
        addTreeChildren(item, child);
    }
}

bool ProjectPanel::filterTreeItem(QTreeWidgetItem* item, const QString& filter)
{
    if (!item) {
        return false;
    }
    const QString needle = filter.trimmed();
    bool childVisible = false;
    for (int i = 0; i < item->childCount(); ++i) {
        childVisible = filterTreeItem(item->child(i), needle) || childVisible;
    }
    const bool isDirectory = item->data(0, Qt::UserRole + 1).toBool();
    const bool selfMatches = needle.isEmpty() ||
        item->text(0).contains(needle, Qt::CaseInsensitive) ||
        item->toolTip(0).contains(needle, Qt::CaseInsensitive);
    const QString selectedType = m_typeFilter ? m_typeFilter->currentData().toString() : QString();
    const QString itemType = item->data(0, Qt::UserRole + 2).toString();
    const bool typeMatches = selectedType.isEmpty() || itemType == selectedType;
    const bool visible = item->parent() == nullptr ||
        (isDirectory ? (selfMatches || childVisible) : (selfMatches && typeMatches));
    item->setHidden(!visible);
    if (isDirectory && childVisible && !needle.isEmpty()) {
        item->setExpanded(true);
    }
    return visible;
}

FsPath ProjectPanel::selectedDirectory() const
{
    if (m_assetGrid->hasFocus()) {
        const QStringList selected = selectedGridPaths();
        if (selected.size() == 1 && QFileInfo(selected.first()).isDir()) return toFsPath(selected.first());
        if (!m_gridDirectory.empty()) return m_gridDirectory;
    }
    const QList<QTreeWidgetItem*> selected = m_tree->selectedItems();
    if (!selected.isEmpty()) {
        const QString path = selected.first()->data(0, Qt::UserRole).toString();
        if (!path.isEmpty()) {
            const QFileInfo info(path);
            if (info.isDir()) {
                return FsPath(ToDodoeString(path));
            }
            return FsPath(ToDodoeString(info.absolutePath()));
        }
    }
    return m_gridDirectory.empty() ? m_viewModel->root() : m_gridDirectory;
}

QStringList ProjectPanel::selectedTreePaths() const
{
    QStringList paths;
    const QList<QTreeWidgetItem*> selected = m_tree->selectedItems();
    for (QTreeWidgetItem* item : selected) {
        const QString path = item->data(0, Qt::UserRole).toString();
        if (!path.isEmpty()) {
            paths << path;
        }
    }
    return paths;
}

QStringList ProjectPanel::selectedGridPaths() const
{
    QStringList paths;
    const QList<QListWidgetItem*> selected = m_assetGrid->selectedItems();
    for (QListWidgetItem* item : selected) {
        if (item->isHidden()) continue;
        const QString path = item->data(Qt::UserRole).toString();
        if (!path.isEmpty()) {
            paths << path;
        }
    }
    return paths;
}

void ProjectPanel::onContextMenu(const QPoint& pos)
{
    QTreeWidgetItem* item = m_tree->itemAt(pos);
    if (item) {
        if (!item->isSelected()) {
            m_tree->clearSelection();
            m_tree->setCurrentItem(item);
            item->setSelected(true);
        }
    } else {
        m_tree->clearSelection();
        m_tree->setCurrentItem(nullptr);
    }
    openAssetMenu(selectedTreePaths(), m_tree->viewport()->mapToGlobal(pos));
}

void ProjectPanel::onGridContextMenu(const QPoint& pos)
{
    QListWidgetItem* item = m_assetGrid->itemAt(pos);
    if (item) {
        if (!item->isSelected()) {
            m_assetGrid->clearSelection();
            m_assetGrid->setCurrentItem(item);
            item->setSelected(true);
        }
    } else {
        m_assetGrid->clearSelection();
        m_assetGrid->setCurrentItem(nullptr);
    }
    openAssetMenu(selectedGridPaths(), m_assetGrid->viewport()->mapToGlobal(pos));
}

void ProjectPanel::openAssetMenu(const QStringList& paths, const QPoint& globalPos)
{
    QMenu menu(this);
    const bool hasAssets = !paths.isEmpty();
    const bool hasFolders = std::any_of(paths.begin(), paths.end(), [](const QString& path) {
        return QFileInfo(path).isDir();
    });
    QAction* openAction = nullptr;
    if (hasAssets && paths.size() == 1) {
        openAction = menu.addAction(tr("Open"));
        menu.addSeparator();
    }
    QMenu* createMenu = menu.addMenu(tr("Create"));
    QAction* newSceneAction = createMenu->addAction(tr("Scene"));
    QAction* newFolderAction = createMenu->addAction(tr("Folder"));
    QAction* newScriptAction = createMenu->addAction(tr("C# Script"));
    QAction* importAssetAction = menu.addAction(tr("Import Asset..."));
    menu.addSeparator();
    QAction* reimportAssetAction = nullptr;
    QAction* duplicateAssetAction = nullptr;
    QAction* copyAssetAction = nullptr;
    QAction* cutAssetAction = nullptr;
    QAction* pasteAssetAction = nullptr;
    QAction* renameAssetAction = nullptr;
    QAction* deleteAssetAction = nullptr;
    QAction* copyPathAction = nullptr;
    QAction* copyGuidAction = nullptr;
    QAction* findReferencesAction = nullptr;
    QAction* revealAssetAction = nullptr;
    if (hasAssets) {
        reimportAssetAction = menu.addAction(paths.size() > 1 ? tr("Reimport Assets") : tr("Reimport Asset"));
        duplicateAssetAction = menu.addAction(paths.size() > 1 ? tr("Duplicate Assets") : tr("Duplicate"));
        copyAssetAction = menu.addAction(tr("Copy"));
        cutAssetAction = menu.addAction(tr("Cut"));
        renameAssetAction = menu.addAction(tr("Rename"));
        renameAssetAction->setShortcut(QKeySequence(Qt::Key_F2));
        renameAssetAction->setEnabled(paths.size() == 1 && canRename(paths.first()));
        deleteAssetAction = menu.addAction(paths.size() > 1 ? tr("Delete Assets") : tr("Delete"));
        // Folder rename preserves child metadata; other folder operations are not offered yet.
        for (QAction* action : {reimportAssetAction, duplicateAssetAction, copyAssetAction,
                               cutAssetAction, deleteAssetAction}) action->setEnabled(!hasFolders);
        menu.addSeparator();
        copyPathAction = menu.addAction(tr("Copy Path"));
        if (paths.size() == 1 && !hasFolders) {
            copyGuidAction = menu.addAction(tr("Copy GUID"));
            findReferencesAction = menu.addAction(tr("Find References"));
        }
        revealAssetAction = menu.addAction(tr("Show in Explorer"));
        menu.addSeparator();
    }
    pasteAssetAction = menu.addAction(tr("Paste"));
    pasteAssetAction->setEnabled(m_viewModel->hasClipboard());
    QAction* refreshAction = menu.addAction(tr("Refresh"));
    QAction* chosen = menu.exec(globalPos);
    if (!chosen) {
        return;
    }
    if (chosen == openAction) {
        openAssets(paths);
    } else if (chosen == newSceneAction) {
        onNewScene();
    } else if (chosen == newFolderAction) {
        onNewFolder();
    } else if (chosen == newScriptAction) {
        onCreateScript();
    } else if (chosen == importAssetAction) {
        onImportAsset();
    } else if (chosen == reimportAssetAction) {
        reimportAssets(paths);
    } else if (chosen == duplicateAssetAction) {
        duplicateAssets(paths);
    } else if (chosen == copyAssetAction) {
        copyAssets(paths);
    } else if (chosen == cutAssetAction) {
        cutAssets(paths);
    } else if (chosen == pasteAssetAction) {
        pasteAssets();
    } else if (chosen == renameAssetAction) {
        renameAsset(paths.first());
    } else if (chosen == deleteAssetAction) {
        deleteAssets(paths);
    } else if (chosen == copyPathAction) {
        copyAssetPaths(paths);
    } else if (chosen == copyGuidAction) {
        copyAssetGuid(paths);
    } else if (chosen == findReferencesAction) {
        findAssetReferences(paths);
    } else if (chosen == revealAssetAction) {
        revealAssets(paths);
    } else if (chosen == refreshAction) {
        refresh();
    }
}

void ProjectPanel::openAssets(const QStringList& paths)
{
    if (paths.isEmpty()) {
        return;
    }
    const QString path = paths.first();
    if (QFileInfo(path).isDir()) {
        navigateTo(toFsPath(path));
        return;
    }
    if (openScriptIfNeeded(path)) {
        return;
    }
    const QString suffix = QFileInfo(path).suffix().toLower();
    if (suffix == QLatin1String("doscn")) {
        if (!m_context.confirmUnsavedChanges || m_context.confirmUnsavedChanges()) {
            m_context.documents().openDocument(ToDodoeString(path));
        }
    } else if (suffix == QLatin1String("tsx") || suffix == QLatin1String("tmj") ||
               suffix == QLatin1String("tmx")) {
        auto* dialog = new TilesetPreviewDialog(
            path, ToQString(m_viewModel->root().string()), this);
        dialog->setAttribute(Qt::WA_DeleteOnClose);
        dialog->show();
    }
}

bool ProjectPanel::openScriptIfNeeded(const QString& path)
{
    const QString suffix = QFileInfo(path).suffix().toLower();
    if (suffix == QLatin1String("cs")) {
        emit scriptOpenRequested(path);
        return true;
    }
    return false;
}

void ProjectPanel::copyAssets(const QStringList& paths)
{
    m_viewModel->copyAssets(ToPaths(paths));
}

void ProjectPanel::cutAssets(const QStringList& paths)
{
    m_viewModel->cutAssets(ToPaths(paths));
}

void ProjectPanel::pasteAssets()
{
    FsPath dir = selectedDirectory();
    if (dir.empty()) {
        dir = m_viewModel->root();
    }
    m_viewModel->pasteAssets(dir);
}

void ProjectPanel::copyAssetPaths(const QStringList& paths)
{
    QStringList absolute;
    for (const QString& path : paths) {
        absolute << QFileInfo(path).absoluteFilePath();
    }
    if (!absolute.isEmpty()) {
        QGuiApplication::clipboard()->setText(absolute.join(QLatin1Char('\n')));
    }
}

void ProjectPanel::copyAssetGuid(const QStringList& paths)
{
    if (paths.isEmpty()) {
        return;
    }
    const UInt64 guid = m_viewModel->guidForPath(ToDodoeString(paths.first()));
    if (guid == 0) {
        QMessageBox::information(this, tr("Copy GUID"), tr("This file has no imported asset GUID yet."));
        return;
    }
    QGuiApplication::clipboard()->setText(QString::number(static_cast<qulonglong>(guid)));
}

void ProjectPanel::findAssetReferences(const QStringList& paths)
{
    if (paths.isEmpty()) {
        return;
    }
    const UInt64 guid = m_viewModel->guidForPath(ToDodoeString(paths.first()));
    if (guid == 0) {
        QMessageBox::information(this, tr("Find References"),
                                 tr("This file has no imported asset GUID yet."));
        return;
    }
    const DynamicArray<String> holderNames = m_viewModel->referenceHolders(guid);
    if (holderNames.empty()) {
        QMessageBox::information(this, tr("Find References"),
                                 tr("No entities reference this asset."));
        return;
    }
    QStringList holders;
    for (const String& holder : holderNames) {
        holders << ToQString(holder);
    }
    QMessageBox::information(this, tr("Find References"),
                             tr("Referenced by %1 entity/entities:\n%2")
                                 .arg(holders.size())
                                 .arg(holders.join(QLatin1Char('\n'))));
}

void ProjectPanel::handleAssetDrop(const QStringList& paths, const QStringList& externalFiles,
                                   const QString& targetDir)
{
    FsPath dir = targetDir.isEmpty()
        ? m_gridDirectory : FsPath(ToDodoeString(targetDir));
    if (dir.empty()) {
        dir = m_viewModel->root();
    }
    if (!paths.isEmpty()) {
        moveAssetsTo(paths, dir);
    }
    if (!externalFiles.isEmpty()) {
        importExternalFiles(externalFiles, dir);
    }
}

void ProjectPanel::moveAssetsTo(const QStringList& paths, const FsPath& targetDir)
{
    m_viewModel->moveAssetsTo(ToPaths(paths), targetDir);
}

void ProjectPanel::importExternalFiles(const QStringList& files, const FsPath& targetDir)
{
    m_viewModel->importExternalFiles(ToPaths(files), targetDir);
}

void ProjectPanel::reimportAssets(const QStringList& paths)
{
    const DynamicArray<String> failed = m_viewModel->reimportAssets(ToPaths(paths));
    for (const String& path : failed) {
        QMessageBox::warning(this, tr("Reimport Asset"),
                             tr("The asset could not be reimported:\n%1").arg(ToQString(path)));
    }
}

void ProjectPanel::duplicateAssets(const QStringList& paths)
{
    m_viewModel->duplicateAssets(ToPaths(paths));
}

void ProjectPanel::renameAsset(const QString& path)
{
    if (!canRename(path)) return;
    for (int i = 0; i < m_assetGrid->count(); ++i) {
        auto* item = m_assetGrid->item(i);
        if (item->data(Qt::UserRole).toString() == path) {
            m_assetGrid->editItem(item);
            return;
        }
    }
    for (QTreeWidgetItemIterator it(m_tree); *it; ++it) {
        if ((*it)->data(0, Qt::UserRole).toString() == path) {
            m_tree->editItem(*it);
            return;
        }
    }
}

bool ProjectPanel::canRename(const QString& path) const
{
    const QString relative = QDir(ToQString(m_viewModel->root().string())).relativeFilePath(path);
    return !path.isEmpty() && relative != QStringLiteral(".") && relative != QStringLiteral("..")
        && !relative.startsWith(QStringLiteral("../")) && !QDir::isAbsolutePath(relative);
}

void ProjectPanel::commitRename(const QString& path, const QString& displayName)
{
    const QFileInfo oldInfo(path);
    if (!canRename(path) || displayName == oldInfo.fileName()) return;
    QString name = displayName.trimmed();
    if (!oldInfo.isDir() && !oldInfo.suffix().isEmpty()
        && name.endsWith(QLatin1Char('.') + oldInfo.suffix(), Qt::CaseInsensitive)) {
        name.chop(oldInfo.suffix().size() + 1);
    }
    // The item delegate still owns this row during itemChanged; refresh on the next turn.
    const QString oldDirectory = ToQString(m_gridDirectory.string());
    QTimer::singleShot(0, this, [this, path, name, oldDirectory]() {
        String outPath;
        const ProjectOperationResult result =
            m_viewModel->renameAsset(ToDodoeString(path), ToDodoeString(name), outPath);
        if (result == ProjectOperationResult::ImportRejected) {
            QMessageBox::warning(this, tr("Rename Asset"),
                                 tr("The asset importer rejected the renamed file; the rename was reverted."));
        } else if (result != ProjectOperationResult::Ok) {
            QMessageBox::warning(this, tr("Rename Asset"), tr("Could not rename the asset."));
        }
        if (result == ProjectOperationResult::Ok) {
            const QString relative = QDir(path).relativeFilePath(oldDirectory);
            if (relative == QStringLiteral(".") || (!relative.startsWith(QStringLiteral(".."))
                && !QDir::isAbsolutePath(relative))) {
                m_gridDirectory = toFsPath(QDir(ToQString(outPath)).filePath(relative));
            }
            m_navigationHistory.clear();
            m_navigationIndex = -1;
        }
        reloadAssets();
        if (result == ProjectOperationResult::Ok) {
            const QString renamed = ToQString(outPath);
            for (int i = 0; i < m_assetGrid->count(); ++i) {
                auto* item = m_assetGrid->item(i);
                if (item->data(Qt::UserRole).toString() == renamed) {
                    m_assetGrid->setCurrentItem(item);
                    return;
                }
            }
            selectTreeAsset(renamed);
        }
    });
}

void ProjectPanel::deleteAssets(const QStringList& paths)
{
    if (paths.isEmpty()) {
        return;
    }
    QStringList referenced;
    for (const QString& path : paths) {
        if (QFileInfo(path).isDir()) return;
        const UInt64 guid = m_viewModel->guidForPath(ToDodoeString(path));
        if (guid == 0) {
            continue;
        }
        const DynamicArray<String> holderNames = m_viewModel->referenceHolders(guid);
        if (!holderNames.empty()) {
            QStringList holders;
            for (const String& holder : holderNames) {
                holders << ToQString(holder);
            }
            referenced << tr("%1 (used by: %2)")
                .arg(QFileInfo(path).fileName(), holders.join(QStringLiteral(", ")));
        }
    }
    QString message = paths.size() == 1
        ? tr("Delete the selected asset from the project?")
        : tr("Delete %1 selected assets from the project?").arg(paths.size());
    if (!referenced.isEmpty()) {
        message += QStringLiteral("\n\n") + tr("Referenced assets will break:") +
                   QStringLiteral("\n") + referenced.join(QStringLiteral("\n"));
    }
    if (QMessageBox::question(this, tr("Delete Asset"), message,
                              QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) {
        return;
    }
    const DynamicArray<String> failed = m_viewModel->deleteAssets(ToPaths(paths));
    if (!failed.empty()) {
        QStringList failedPaths;
        for (const String& path : failed) {
            failedPaths << ToQString(path);
        }
        QMessageBox::warning(this, tr("Delete Asset"),
                             tr("Could not delete:\n%1").arg(failedPaths.join(QStringLiteral("\n"))));
    }
}

void ProjectPanel::revealAssets(const QStringList& paths)
{
    QStringList revealed;
    for (const QString& path : paths) {
        const QString dir = QFileInfo(path).absolutePath();
        if (dir.isEmpty() || revealed.contains(dir)) {
            continue;
        }
        revealed << dir;
        QDesktopServices::openUrl(QUrl::fromLocalFile(dir));
    }
}

void ProjectPanel::onImportAsset()
{
    const QString source = QFileDialog::getOpenFileName(
        this, tr("Import Asset"), QString(),
        tr("Assets (*.png *.jpg *.jpeg *.bmp *.gif *.tga *.psd *.hdr *.obj *.fbx *.gltf *.glb "
           "*.tmj *.tsx *.wav *.ogg *.mp3 *.flac *.shader *.cs *.prefab);;All Files (*)"));
    if (source.isEmpty() || m_viewModel->root().empty()) {
        return;
    }

    const FsPath destinationDir = selectedDirectory();
    if (destinationDir.empty()) {
        return;
    }
    ProjectOperationResult result = m_viewModel->importAsset(
        ToDodoeString(source), destinationDir, false);
    if (result == ProjectOperationResult::DestinationExists) {
        const auto choice = QMessageBox::question(
            this, tr("Import Asset"), tr("An asset with this name already exists. Replace it?"),
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
        if (choice != QMessageBox::Yes) {
            return;
        }
        result = m_viewModel->importAsset(ToDodoeString(source), destinationDir, true);
    }
    if (result == ProjectOperationResult::ImportRejected) {
        QMessageBox::warning(
            this, tr("Import Asset"),
            tr("The file was copied into Assets, but no importer accepted its format."));
    } else if (result == ProjectOperationResult::CopyFailed) {
        QMessageBox::warning(this, tr("Import Asset"), tr("Could not copy the selected file."));
    } else if (result == ProjectOperationResult::SourceMissing) {
        QMessageBox::warning(this, tr("Import Asset"), tr("The selected file does not exist."));
    }
}

void ProjectPanel::updatePreview(QTreeWidgetItem* item)
{
    if (!item) {
        return;
    }
    const QString path = item->data(0, Qt::UserRole).toString();
    if (item->data(0, Qt::UserRole + 1).toBool()) {
        navigateTo(toFsPath(path));
    }
}

void ProjectPanel::populateAssetGrid(const FsPath& directory)
{
    if (!m_assetGrid) {
        return;
    }
    m_gridDirectory = directory;
    const QSignalBlocker blocker(m_assetGrid);
    const QStringList previousSelection = selectedGridPaths();
    m_assetGrid->clear();
    DynamicArray<ProjectGridEntry> entries;
    const bool searching = !m_filter->text().trimmed().isEmpty()
        || !m_typeFilter->currentData().toString().isEmpty();
    if (searching && m_viewModel->tree()) {
        const auto collect = [&](auto&& self, const ProjectTreeNode& node) -> void {
            for (const auto& child : node.children) {
                entries.push_back({child.path, child.name, child.isDirectory, child.type, child.uuid, child.dirty});
                if (child.isDirectory) self(self, child);
            }
        };
        collect(collect, *m_viewModel->tree());
    } else {
        entries = m_viewModel->buildGrid(directory);
    }
    QCollator collator;
    collator.setNumericMode(true);
    collator.setCaseSensitivity(Qt::CaseInsensitive);
    std::sort(entries.begin(), entries.end(), [&collator](const auto& left, const auto& right) {
        if (left.isDirectory != right.isDirectory) return left.isDirectory;
        return collator.compare(ToQString(left.name), ToQString(right.name)) < 0;
    });
    const QString searchText = m_filter->text().trimmed();
    const QString searchType = m_typeFilter->currentData().toString();
    for (const ProjectGridEntry& entry : entries) {
        if (!searchText.isEmpty() && !ToQString(entry.name).contains(searchText, Qt::CaseInsensitive)) continue;
        if (!searchType.isEmpty() && (entry.isDirectory || ToQString(entry.type) != searchType)) continue;
        auto* item = new QListWidgetItem(m_assetGrid);
        item->setData(Qt::UserRole, ToQString(entry.path));
        item->setData(Qt::UserRole + 2, ToQString(entry.type));
        item->setData(Qt::UserRole + 3, entry.isDirectory);
        item->setText(ToQString(entry.name));
        if (canRename(ToQString(entry.path))) item->setFlags(item->flags() | Qt::ItemIsEditable);
        if (entry.isDirectory) {
            item->setIcon(editorAssetIcon({}, ToQString(entry.path), true));
            continue;
        }
        item->setData(Qt::UserRole + 1, QString::number(static_cast<qulonglong>(entry.uuid)));
        if (entry.uuid != 0 || !entry.type.empty()) {
            item->setToolTip(QStringLiteral("%1\n%2").arg(ToQString(entry.type),
                                                            ToQString(entry.path)));
            const QPixmap thumbnail = loadThumbnail(entry.path, entry.type);
            item->setIcon(thumbnail.isNull()
                              ? editorAssetIcon(ToQString(entry.type), ToQString(entry.path))
                              : QIcon(thumbnail));
            if (entry.dirty) item->setToolTip(item->toolTip() + tr("\nImport required"));
        } else {
            item->setIcon(editorAssetIcon({}, ToQString(entry.path)));
        }
    }
    applyGridFilter();
    bool selectionVisible = false;
    for (int i = 0; i < m_assetGrid->count(); ++i) {
        auto* item = m_assetGrid->item(i);
        const bool selected = !item->isHidden() && previousSelection.contains(item->data(Qt::UserRole).toString());
        item->setSelected(selected);
        selectionVisible = selectionVisible || selected;
    }
    if (!previousSelection.isEmpty() && !selectionVisible
        && m_context.selection().target() == EditorSelection::Target::Asset) {
        m_context.selection().clear();
        emit assetPathSelected(QString());
    }
}

void ProjectPanel::navigateTo(const FsPath& directory, bool record, bool updateSelection)
{
    const QString root = ToQString(m_viewModel->root().string());
    const QString path = QDir::cleanPath(ToQString(directory.string()));
    const QString relative = QDir(root).relativeFilePath(path);
    if (root.isEmpty() || relative == QStringLiteral("..") || relative.startsWith(QStringLiteral("../"))
        || QDir::isAbsolutePath(relative) || !QFileInfo(path).isDir()) return;
    if (record && (m_navigationIndex < 0 || m_navigationHistory.value(m_navigationIndex) != path)) {
        while (m_navigationHistory.size() > m_navigationIndex + 1) m_navigationHistory.removeLast();
        m_navigationHistory.append(path);
        m_navigationIndex = m_navigationHistory.size() - 1;
    }
    if (updateSelection) {
        const QSignalBlocker searchBlocker(m_filter);
        const QSignalBlocker typeBlocker(m_typeFilter);
        m_filter->clear();
        m_typeFilter->setCurrentIndex(0);
        if (m_tree->topLevelItemCount() > 0) filterTreeItem(m_tree->topLevelItem(0), QString());
    }
    populateAssetGrid(toFsPath(path));
    const QSignalBlocker blocker(m_tree);
    selectTreeAsset(path);
    m_breadcrumb->setText(relative == QStringLiteral(".") ? QFileInfo(root).fileName()
        : QFileInfo(root).fileName() + QStringLiteral(" / ") + relative);
    m_breadcrumb->setToolTip(path);
    m_backButton->setEnabled(m_navigationIndex > 0);
    m_upButton->setEnabled(relative != QStringLiteral("."));
    if (updateSelection) {
        m_context.selection().clear();
        emit assetPathSelected(path);
    }
}

void ProjectPanel::applyGridFilter()
{
    if (!m_assetGrid) return;
    const QString needle = m_filter->text().trimmed();
    const QString type = m_typeFilter->currentData().toString();
    int visible = 0;
    const QSignalBlocker blocker(m_assetGrid);
    for (int i = 0; i < m_assetGrid->count(); ++i) {
        auto* item = m_assetGrid->item(i);
        const bool folder = item->data(Qt::UserRole + 3).toBool();
        const bool matches = (needle.isEmpty() || item->text().contains(needle, Qt::CaseInsensitive))
            && (type.isEmpty() || (!folder && item->data(Qt::UserRole + 2).toString() == type));
        item->setHidden(!matches);
        if (!matches) item->setSelected(false);
        if (matches) ++visible;
    }
    if (m_itemCount) m_itemCount->setText(visible == 0 ? tr("No matching assets") : tr("%1 items").arg(visible));
}

void ProjectPanel::setListMode(bool enabled)
{
    m_assetGrid->setViewMode(enabled ? QListView::ListMode : QListView::IconMode);
    m_assetGrid->setFlow(enabled ? QListView::TopToBottom : QListView::LeftToRight);
    m_assetGrid->setWrapping(!enabled);
    m_assetGrid->setWordWrap(false);
    m_assetGrid->setIconSize(enabled ? QSize(22, 22) : QSize(72, 72));
    m_assetGrid->setGridSize(enabled ? QSize() : QSize(104, 110));
    m_assetGrid->setSpacing(enabled ? 2 : 6);
    m_assetGrid->setMovement(QListView::Static);
}

void ProjectPanel::selectTreeAsset(const QString& path)
{
    const String normalized = AssetController::normalizePath(toFsPath(path));
    const auto items = m_tree->findItems(QString(), Qt::MatchContains | Qt::MatchRecursive);
    for (QTreeWidgetItem* item : items) {
        if (AssetController::normalizePath(toFsPath(item->data(0, Qt::UserRole).toString())) == normalized) {
            m_tree->setCurrentItem(item);
            return;
        }
    }
}

QPixmap ProjectPanel::loadThumbnail(const String& path, const String& type)
{
    const QString qpath = ToQString(path);
    const QString key = ToQString(AssetController::normalizePath(FsPath(path.c_str())));
    const qint64 mtime = QFileInfo(qpath).lastModified().toMSecsSinceEpoch();
    const auto it = m_thumbnailCache.constFind(key);
    if (it != m_thumbnailCache.constEnd() && it->first == mtime) {
        return it->second;
    }

    QPixmap pixmap;
    if (GetIsImageAsset(type, FsPath(path.c_str()))) {
        QImage image(qpath);
        if (!image.isNull()) {
            pixmap = QPixmap::fromImage(image.scaled(
                QSize(72, 72), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        }
    } else {
        Json out;
        if (m_viewModel->queryThumbnail(path, 96, out) && out.is_object()) {
            const int width = out.value("width", 0);
            const int height = out.value("height", 0);
            if (width > 0 && height > 0 && out.contains("data") && out["data"].is_string()) {
                const QByteArray bytes = QByteArray::fromBase64(
                    QByteArray::fromStdString(out["data"].get<String>()));
                if (bytes.size() >= width * height * 4) {
                    const QImage image(reinterpret_cast<const uchar*>(bytes.constData()),
                                       width, height, width * 4, QImage::Format_RGBA8888);
                    if (!image.isNull()) {
                        pixmap = QPixmap::fromImage(image.copy().scaled(
                            QSize(72, 72), Qt::KeepAspectRatio, Qt::SmoothTransformation));
                    }
                }
            }
        }
    }

    if (!pixmap.isNull()) {
        m_thumbnailCache.insert(key, qMakePair(mtime, pixmap));
    }
    return pixmap;
}

void ProjectPanel::onNewScene()
{
    bool ok = false;
    const QString name = QInputDialog::getText(
        this, tr("New Scene"), tr("Scene name:"), QLineEdit::Normal,
        tr("New Scene"), &ok);
    if (!ok || name.trimmed().isEmpty()) {
        return;
    }
    const FsPath dir = selectedDirectory();
    m_viewModel->createScene(dir, ToDodoeString(name.trimmed()));
}

void ProjectPanel::onNewFolder()
{
    bool ok = false;
    const QString name = QInputDialog::getText(
        this, tr("New Folder"), tr("Folder name:"), QLineEdit::Normal,
        tr("New Folder"), &ok);
    if (!ok || name.trimmed().isEmpty()) {
        return;
    }
    m_viewModel->createFolder(selectedDirectory(), ToDodoeString(name.trimmed()));
}

QString ProjectPanel::loadScriptTemplate() const
{
    const QDir appDir(QApplication::applicationDirPath());
    const QStringList candidates = {
        appDir.filePath(QStringLiteral("resources/template/CakeBehaviour.cs.mustache")),
        appDir.absoluteFilePath(QStringLiteral("../../engine/template/CakeBehaviour.cs.mustache")),
    };
    for (const QString& candidate : candidates) {
        QFile file(candidate);
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            return QString::fromUtf8(file.readAll());
        }
    }
    return QString();
}

void ProjectPanel::onCreateScript()
{
    bool ok = false;
    const QString name = QInputDialog::getText(
        this, tr("New Script"), tr("Script name:"), QLineEdit::Normal,
        tr("NewScript"), &ok).trimmed();
    if (!ok || name.isEmpty()) {
        return;
    }
    FsPath dir = selectedDirectory();
    if (dir.empty()) {
        dir = m_viewModel->root();
    }
    const QString scriptTemplate = loadScriptTemplate();
    if (scriptTemplate.isEmpty()) {
        QMessageBox::warning(this, tr("New Script"),
                             tr("Could not load the script template CakeBehaviour.cs.mustache."));
        return;
    }
    const String target = m_viewModel->writeScript(
        dir, ToDodoeString(name + QStringLiteral(".cs")),
        ToDodoeString(scriptTemplate.arg(name)));
    if (target.empty()) {
        QMessageBox::warning(this, tr("New Script"), tr("Could not create the script file."));
        return;
    }
    emit scriptOpenRequested(ToQString(target));
}

void ProjectPanel::onDocumentDoubleClicked(QTreeWidgetItem* item, int column)
{
    (void)column;
    if (!item) {
        return;
    }
    if (item->data(0, Qt::UserRole + 1).toBool()) {
        return;
    }
    const QString path = item->data(0, Qt::UserRole).toString();
    if (path.isEmpty()) {
        return;
    }
    openAssets(QStringList{path});
}

} // namespace cakery
