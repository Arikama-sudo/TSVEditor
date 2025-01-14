#include "columndialog.h"
#include "ui_columndialog.h"

#include <QPushButton>

ColumnDialog::ColumnDialog(const QString &initialText, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ColumnDialog)
{
    ui->setupUi(this);

    ui->buttonBox->button(QDialogButtonBox::Ok)->setText("Применить");
    ui->buttonBox->button(QDialogButtonBox::Cancel)->setText("Отмена");

    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    ui->lineEdit->setText(initialText);
    ui->lineEdit->selectAll();
}

ColumnDialog::~ColumnDialog()
{
    delete ui;
}

QString ColumnDialog::getColumnName() const {
    return ui->lineEdit->text();
}
