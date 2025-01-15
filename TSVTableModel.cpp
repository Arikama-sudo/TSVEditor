#include "TSVTableModel.h"

#include <QFile>
#include <QTextStream>
#include <QDebug>

TSVTableModel::TSVTableModel(QObject *parent)
    : QAbstractTableModel(parent) {}

int TSVTableModel::rowCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
    return m_data.size();
}

int TSVTableModel::columnCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);
    return m_headers.size();
}

QVariant TSVTableModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || role != Qt::DisplayRole) {
        return QVariant();
    }
    return m_data[index.row()][index.column()];
}

bool TSVTableModel::setData(const QModelIndex &index, const QVariant &value, int role) {
    if (!index.isValid() || role != Qt::EditRole) {
        return false;
    }
    m_data[index.row()][index.column()] = value.toString();
    emit dataChanged(index, index);
    return true;
}

QVariant TSVTableModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole) {
        return QVariant();
    }

    if (orientation == Qt::Horizontal) {
        return m_headers[section];
    }

    return QVariant();
}

bool TSVTableModel::setHeaderData(int section, Qt::Orientation orientation, const QVariant &value, int role) {
    if (role != Qt::EditRole || orientation != Qt::Horizontal) {
        return false;
    }
    m_headers[section] = value.toString();
    emit headerDataChanged(orientation, section, section);
    return true;
}

Qt::ItemFlags TSVTableModel::flags(const QModelIndex &index) const {
    if (!index.isValid()) {
        return Qt::NoItemFlags;
    }
    return Qt::ItemIsSelectable | Qt::ItemIsEditable | Qt::ItemIsEnabled;
}

void TSVTableModel::sort(int column, Qt::SortOrder order)
{
    if (column < 0 || column >= columnCount()) {
        return;
    }

    std::sort(m_data.begin(), m_data.end(),
              [column, order](const QVector<QString> &a, const QVector<QString> &b) {
                  if (order == Qt::AscendingOrder)
                      return a[column] < b[column];
                  else
                      return a[column] > b[column];
              });

    emit dataChanged(index(0, 0), index(rowCount() - 1, columnCount() - 1));
}

void TSVTableModel::addRow() {
    beginInsertRows(QModelIndex(), rowCount(), rowCount());
    QVector<QString> newRow(columnCount(), "");
    m_data.append(newRow);
    endInsertRows();
}

void TSVTableModel::removeRow(int row) {
    if (row < 0 || row >= rowCount()) {
        return;
    }
    beginRemoveRows(QModelIndex(), row, row);
    m_data.removeAt(row);
    endRemoveRows();
}

void TSVTableModel::addColumn(const QString &header) {
    beginInsertColumns(QModelIndex(), columnCount(), columnCount());
    m_headers.append(header);
    for (auto &row : m_data) {
        row.append("");
    }
    endInsertColumns();
}

void TSVTableModel::removeColumn(int column) {
    if (column < 0 || column >= columnCount()) {
        return;
    }
    beginRemoveColumns(QModelIndex(), column, column);
    m_headers.removeAt(column);
    for (auto &row : m_data) {
        row.removeAt(column);
    }
    endRemoveColumns();
}

bool TSVTableModel::loadFromFile(const QString &filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Ошибка при открытии файла: " << filePath;
        return false;
    }

    QTextStream in(&file);

    QString headerLine = in.readLine();
    if (headerLine.isEmpty()) {
        qDebug() << "Ошибка: пустой файл или отсутствуют заголовки.";
        file.close();
        return false;
    }
    m_headers = headerLine.split("\t");

    m_data.clear();

    int lineNumber = 1;
    while (!in.atEnd()) {
        lineNumber++;
        QString line = in.readLine();
        QStringList fields = line.split("\t");

        if (fields.size() != m_headers.size()) {
            qDebug() << "Ошибка при парсинге строки номер " << lineNumber
                     << ": ожидалось " << m_headers.size() << " колонок, получено " << fields.size()
                     << ". Содержание строки: " << line;
            continue;
        }

        m_data.append(fields.toVector());
    }

    file.close();
    emit layoutChanged();
    return true;
}

bool TSVTableModel::saveToFile(const QString &filePath) const {
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "Ошибка при сохранении в файл: " << filePath;
        return false;
    }

    QTextStream out(&file);
    out << m_headers.join("\t") << "\n";

    for (const auto &row : m_data) {
        out << QStringList(row.toList()).join("\t") << "\n";
    }

    file.close();
    return true;
}
