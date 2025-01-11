#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , model(new TSVTableModel(this))
{
    ui->setupUi(this);
    ui->tableView->setModel(model);

    model->loadFromFile("file.tsv");
}

MainWindow::~MainWindow()
{
    delete ui;
}


