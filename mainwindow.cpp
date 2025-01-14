#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , model(new TSVTableModel(this))
{
    ui->setupUi(this);
    ui->tableView->setModel(model);

    connect(ui->openAction, &QAction::triggered, this, &MainWindow::openFile);
    connect(ui->saveAction, &QAction::triggered, this, &MainWindow::saveFile);
    connect(ui->exitAction, &QAction::triggered, this, &MainWindow::exitApplication);

    connect(model, &QAbstractItemModel::columnsInserted, this, &MainWindow::updateAddRowButtonState);
    connect(model, &QAbstractItemModel::columnsRemoved, this, &MainWindow::updateAddRowButtonState);

    connect(ui->tableView->selectionModel(), &QItemSelectionModel::selectionChanged, this, &MainWindow::updateDeleteRowButtonState);

    connect(ui->tableView->horizontalHeader(), &QHeaderView::sectionDoubleClicked, this, &MainWindow::onHeaderDoubleClicked);

    updateDeleteRowButtonState();
    updateAddRowButtonState();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    QMessageBox::StandardButton reply;
    reply = confirmExit();

    if (reply == QMessageBox::Yes) {
        event->accept();
    } else {
        event->ignore();
    }
}

QMessageBox::StandardButton MainWindow::confirmExit(){
    QMessageBox::StandardButton reply;
    if (currentFilePath.isEmpty()) return QMessageBox::Yes; // если файл не был открыт
    reply = QMessageBox::question(this, tr("Выход"),
                                  tr("Вы уверены, что хотите выйти? Все несохранненные изменения будут потеряны "),
                                  QMessageBox::Yes | QMessageBox::No);

    return reply;
}

void MainWindow::openFile()
{
    QString filePath = QFileDialog::getOpenFileName(this, tr("Открыть файл"), "", tr("TSV Files (*.tsv)"));
    if (!filePath.isEmpty()) {
        currentFilePath = filePath;
        model->loadFromFile(filePath);
        updateAddRowButtonState();
    }
}

void MainWindow::saveFile()
{
    QString filePath = QFileDialog::getSaveFileName(this, tr("Сохранить файл"), currentFilePath, tr("TSV Files (*.tsv)"));
    if (!filePath.isEmpty()) {
        if (!filePath.endsWith(".tsv", Qt::CaseInsensitive)) {
            filePath += ".tsv";
        }
        model->saveToFile(filePath);
    }
}

void MainWindow::exitApplication() {
    QMessageBox::StandardButton reply;
    reply = confirmExit();
    if (reply == QMessageBox::Yes) {
        QApplication::quit();
    }
}

void MainWindow::updateAddRowButtonState()
{
    ui->addRowButton->setEnabled(model->columnCount() > 0);
}

void MainWindow::updateDeleteRowButtonState()
{
    bool hasSelection = ui->tableView->selectionModel()->hasSelection();
    ui->deleteRowButton->setEnabled(hasSelection);
}

void MainWindow::on_addRowButton_clicked()
{
    model->addRow();
    ui->tableView->scrollToBottom();
}


void MainWindow::on_deleteRowButton_clicked()
{
    QModelIndex currentIndex = ui->tableView->currentIndex();
    if (!currentIndex.isValid()) {
        return;
    }
    model->removeRow(currentIndex.row());
}


void MainWindow::on_addColumnButton_clicked()
{
    ColumnDialog dialog("", this);

    if (dialog.exec() == QDialog::Accepted) {
        model->addColumn(dialog.getColumnName());
    }
}

void MainWindow::onHeaderDoubleClicked(int section)
{
    QString currentHeader = model->headerData(section, Qt::Horizontal).toString();
    ColumnDialog dialog(currentHeader, this);

    if (dialog.exec() == QDialog::Accepted) {
        model->setHeaderData(section, Qt::Horizontal, dialog.getColumnName());
    }
}
