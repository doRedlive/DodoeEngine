// do@Redlive
#pragma once
#include "dopch.h"

#include <QWidget>

#include "core/bridge/EditorTypes.h"


#include <memory>
#include <string>
#include <vector>

class QFormLayout;

namespace cakery {

class EditorJsonWidget : public QWidget {
    Q_OBJECT
public:
    explicit EditorJsonWidget(const Json& value, QWidget* parent = nullptr);
    EditorJsonWidget(const Json& value,
                     DynamicArray<InspectorFieldMetadata> fields,
                     std::shared_ptr<const DynamicArray<AssetBrowserEntry>> assets,
                     QWidget* parent = nullptr);

    void setValue(const Json& value);
    const Json& value() const { return m_value; }
    void beginInteractiveEdit();
    void endInteractiveEdit();
    ~EditorJsonWidget() override;

signals:
    void valueChanged();
    void fieldChanged(const QString& path);
    void interactiveEditStarted();
    void interactiveEditFinished();

private:
    void rebuild();
    void buildField(QFormLayout* form, const String& key, const String& path,
                    const Json& value, const InspectorFieldMetadata* metadata = nullptr);
    const InspectorFieldMetadata* metadataForPath(const String& path) const;
    QWidget* buildVectorField(const String& path, const Json& value);
    QWidget* buildColorField(const String& path, const Json& value);
    QWidget* buildBoolField(const String& path, const Json& value);
    QWidget* buildLayerField(const String& key, const String& path,
                             const Json& value);
    QWidget* buildAssetReferenceField(const String& path, const Json& value,
                                      const InspectorFieldMetadata& metadata);
    Json& valueAt(const String& path);
    const DynamicArray<AssetBrowserEntry>& assets() const;

    Json m_value;
    bool m_interactiveEdit = false;
    DynamicArray<InspectorFieldMetadata> m_fields;
    std::shared_ptr<const DynamicArray<AssetBrowserEntry>> m_assets;
};

} // namespace cakery
