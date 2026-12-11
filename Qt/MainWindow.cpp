
#include "MainWindow.h"
#include "Tree.h"

#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QDir>
#include <QFileInfo>
#include <QFileInfoList>
#include <QIcon>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    QWidget *central = new QWidget(this);

    QHBoxLayout *layout = new QHBoxLayout();
    QVBoxLayout *rightLayout = new QVBoxLayout();
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setSpacing(0);

    tree = new Tree(this, "Project");

    QWidget *editor = new QWidget();
    QWidget *terminal = new QWidget();

    rightLayout->addWidget(editor, 3);
    rightLayout->addWidget(terminal, 1);

    layout->addWidget(tree, 1);
    layout->addLayout(rightLayout);

    central->setLayout(layout);
    setCentralWidget(central);

    resize(600, 400);
}

void MainWindow::populateTreeItem(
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

void MainWindow::populateTree(const QString &path)
{
    QDir directory(path);

    QFileInfoList entries = directory.entryInfoList(
        QDir::AllEntries | QDir::NoDotAndDotDot,
        QDir::DirsFirst | QDir::Name);

    for (const QFileInfo &entry : entries)
    {
        QTreeWidgetItem *item = new QTreeWidgetItem(tree);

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
