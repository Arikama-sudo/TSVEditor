#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "TSVTableModel.h"
#include "columndialog.h"

#include <QMainWindow>
#include <QCloseEvent>
#include <QTableView>
#include <QMessageBox>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;
    QMessageBox::StandardButton confirmExit();

private:
    Ui::MainWindow *ui;

    QTableView *tableView;
    TSVTableModel *model;

    QString currentFilePath;

private slots:
    void openFile();
    void saveFile();
    void exitApplication();

    void updateAddRowButtonState();
    void updateDeleteRowButtonState();
    void updateDeleteColumnButtonState();

    void on_addRowButton_clicked();
    void on_deleteRowButton_clicked();
    void on_addColumnButton_clicked();
    void on_deleteColumnButton_clicked();

    void onHeaderDoubleClicked(int section);
};
#endif // MAINWINDOW_H
