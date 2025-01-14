#ifndef COLUMNDIALOG_H
#define COLUMNDIALOG_H

#include <QDialog>

namespace Ui {
class ColumnDialog;
}

class ColumnDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ColumnDialog(const QString &initialText, QWidget *parent = nullptr);
    ~ColumnDialog();

    QString getColumnName() const;

private:
    Ui::ColumnDialog *ui;
};

#endif // COLUMNDIALOG_H
