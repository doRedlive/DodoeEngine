// do@Redlive

#pragma once

#include <QDialog>

#include <QLineEdit>
#include <QListWidget>
#include <vector>

namespace cakery {

    class TagsAndLayersDialog : public QDialog {
        Q_OBJECT

    public:
        explicit TagsAndLayersDialog(QWidget* parent = nullptr);

    private:
        void accept() override;
        void addTag();
        void removeSelectedTag();

        std::vector<QLineEdit*> m_nameEdits;
        QListWidget* m_tagList{ nullptr };
    };

} // namespace cakery
