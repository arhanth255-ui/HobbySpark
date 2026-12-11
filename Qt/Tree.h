#ifndef TREE_H
#define TREE_H

#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QString>

class Tree : public QTreeWidget
{
public:
    explicit Tree(
        QWidget *parent = nullptr,
        const QString &header = "Project");

    void populateTree(const QString &path);

private:
    void populateTreeItem(
        QTreeWidgetItem *parent,
        const QString &path);
};

#endif