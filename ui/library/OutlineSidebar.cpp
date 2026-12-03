#include "ui/library/OutlineSidebar.h"
#include <QSignalBlocker>

OutlineSidebar::OutlineSidebar(QWidget *parent) : QTreeWidget(parent) {
    setObjectName("outlineSidebar"); setHeaderLabel(QStringLiteral("目录")); setIndentation(14);
    connect(this, &QTreeWidget::itemClicked, this, [this](QTreeWidgetItem *item) { emit headingActivated(item->data(0, Qt::UserRole).toInt()); });
    const auto remember = [this](QTreeWidgetItem *item, bool expanded) {
        if (m_restoring || !item) return;
        const QString path = item->data(0, Qt::UserRole + 2).toString();
        if (path.isEmpty()) return;
        auto &paths = m_expanded[m_documentKey];
        if (expanded) paths.insert(path); else paths.remove(path);
    };
    connect(this, &QTreeWidget::itemExpanded, this, [remember](QTreeWidgetItem *item) { remember(item, true); });
    connect(this, &QTreeWidget::itemCollapsed, this, [remember](QTreeWidgetItem *item) { remember(item, false); });
}
void OutlineSidebar::setOutline(const MarkdownOutline &outline, const QString &documentKey) {
    m_documentKey = documentKey;
    const QSignalBlocker blocker(this);
    clear();
    QList<QPair<int, QTreeWidgetItem *>> ancestors;
    QStringList trail;
    for (const auto &heading : outline) {
        while (!ancestors.isEmpty() && ancestors.back().first >= heading.level) { ancestors.removeLast(); trail.removeLast(); }
        auto *item = ancestors.isEmpty() ? new QTreeWidgetItem(this) : new QTreeWidgetItem(ancestors.back().second);
        const QString text = heading.text.isEmpty() ? QStringLiteral("（空标题）") : heading.text;
        item->setText(0, text);
        item->setToolTip(0, QStringLiteral("第 %1 行 · H%2").arg(heading.line + 1).arg(heading.level));
        item->setData(0, Qt::UserRole, heading.position);
        trail.append(text); item->setData(0, Qt::UserRole + 2, trail.join(QChar(0x1f)));
        QFont font = item->font(0); if (heading.level <= 2) font.setBold(true); item->setFont(0, font);
        ancestors.append({heading.level, item});
    }
    m_restoring = true;
    const auto expanded = m_expanded.value(m_documentKey);
    QTreeWidgetItemIterator items(this);
    while (*items) {
        const QString path = (*items)->data(0, Qt::UserRole + 2).toString();
        if (!path.isEmpty()) (*items)->setExpanded(expanded.contains(path));
        ++items;
    }
    m_restoring = false;
}
