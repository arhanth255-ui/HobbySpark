#include "Tree.h"
#include <QTreeWidget>
#include <QDir>
#include <QFileInfo>
#include <QFileInfoList>
#include <QIcon>

Tree::Tree(QWidget *parent, const QString &header)
    : QTreeWidget(parent)
{
    this->setColumnCount(1);
    this->setHeaderLabels({header});

    // Populate the actual project directory
    this->populateTree(QDir::homePath() + "/Desktop/HobbySpark");
}

void Tree::populateTreeItem(
    QTreeWidgetItem *parent,
    const QString &path)
{
    QDir directory(path);

    QFileInfoList entries = directory.entryInfoList(
        QDir::AllEntries | QDir::NoDotAndDotDot,
        QDir::DirsFirst | QDir::Name);

    for (const QFileInfo &entry : entries)
    {
        QTreeWidgetItem *item = new QTreeWidgetItem(parent);

        item->setText(0, entry.fileName());

        if (entry.isDir())
        {
            item->setIcon(0, QIcon::fromTheme("folder"));

            populateTreeItem(item, entry.absoluteFilePath());
        }
        else
        {
            item->setIcon(0, QIcon::fromTheme("text-x-generic"));
        }
    }
}

void Tree::populateTree(const QString &path)
{
    QDir directory(path);

    QFileInfoList entries = directory.entryInfoList(
        QDir::AllEntries | QDir::NoDotAndDotDot,
        QDir::DirsFirst | QDir::Name);

    for (const QFileInfo &entry : entries)
    {
        // 'this' is the Tree widget itself.
        QTreeWidgetItem *item = new QTreeWidgetItem(this);

        item->setText(0, entry.fileName());

        if (entry.isDir())
        {
            item->setIcon(0, QIcon::fromTheme("folder"));

            populateTreeItem(item, entry.absoluteFilePath());
        }
        else
        {
            item->setIcon(0, QIcon::fromTheme("text-x-generic"));
        }
    }
}