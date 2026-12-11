#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTreeWidget>

class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QTreeWidget *tree;

    void populateTree(const QString &path);
    void populateTreeItem(QTreeWidgetItem *parent, const QString &path);
};

#endif
