#pragma once
#include "core/markdown/MarkdownOutline.h"
#include <QHash>
#include <QSet>
#include <QTreeWidget>

class OutlineSidebar : public QTreeWidget {
    Q_OBJECT
public:
    explicit OutlineSidebar(QWidget *parent = nullptr);
    void setOutline(const MarkdownOutline &outline, const QString &documentKey = {});
signals:
    void headingActivated(int position);
private:
    QHash<QString, QSet<QString>> m_expanded;
    QString m_documentKey;
    bool m_restoring = false;
};
