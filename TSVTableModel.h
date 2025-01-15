#ifndef TSVTABLEMODEL_H
#define TSVTABLEMODEL_H

#include <QAbstractTableModel>
#include <QStringList>
#include <QVector>

class TSVTableModel : public QAbstractTableModel {
    Q_OBJECT

public:
    explicit TSVTableModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    bool setHeaderData(int section, Qt::Orientation orientation, const QVariant &value, int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    void sort(int column, Qt::SortOrder order = Qt::AscendingOrder) override;

    void addRow();
    void removeRow(int row);
    void addColumn(const QString &header);
    void removeColumn(int column);

    bool loadFromFile(const QString &filePath);
    bool saveToFile(const QString &filePath) const;

private:
    QStringList m_headers;            // Заголовки столбцов
    QVector<QVector<QString>> m_data; // Табличные данные
};

#endif // TSVTABLEMODEL_H
