#include "data/models/FailedTableModel.h"

FailedTableModel::FailedTableModel(QObject* parent):
    QAbstractTableModel(parent)
{

}

int FailedTableModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return _requests.size();
}


int FailedTableModel::columnCount(const QModelIndex& parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return ColumnCount;
}

QVariant FailedTableModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= _requests.size()) {
        return QVariant();
    }
    const FailedRequest &req = _requests.at(index.row());

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case ColId:
            return req.id;
        case ColMac:
            return req.macAddress;
        case ColErrorCode:
            return req.errorCode;
        case ColErrorMessage:
            return req.errorMessage;
        case ColTime:
            return req.createdAt.toLocalTime().toString("yyyy-MM-dd HH:mm:ss");
        }
    }
    return QVariant();
}

QVariant FailedTableModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal){
        return QVariant();
    }
    switch (section) {
    case ColId: return QStringLiteral("ID");
    case ColMac: return QStringLiteral("MAC-адрес");
    case ColErrorCode: return QStringLiteral("Код ошибки");
    case ColErrorMessage: return QStringLiteral("Сообщение");
    case ColTime: return QStringLiteral("Время");
    default: return QVariant();
    }
}

void FailedTableModel::setRequests(const QVector<FailedRequest>& requests){
    beginResetModel();
    _requests=requests;
    endResetModel();
}