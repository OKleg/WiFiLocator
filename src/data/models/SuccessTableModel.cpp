#include "data/models/SuccessTableModel.h"
#include <QtNumeric>

SuccessTableModel::SuccessTableModel(QObject* parent):
    QAbstractTableModel(parent)
{

}

int SuccessTableModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return _requests.size();
}


int SuccessTableModel::columnCount(const QModelIndex& parent) const
{
    if (parent.isValid()) {
        return 0;
    }
    return ColumnCount;
}


QVariant SuccessTableModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() < 0 || index.row() >= _requests.size()) {
        return QVariant();
    }
    if (role != Qt::DisplayRole && role != Qt::UserRole) {
        return QVariant();
    }

    const SuccessRequest &req = _requests.at(index.row());
    auto formatCoord = [role](double val) -> QVariant {
        if (!qIsFinite(val)) {
            return (role == Qt::DisplayRole) ? QVariant("") : QVariant(-1000.0);
        }
        return (role == Qt::DisplayRole) ? QVariant(QString::number(val, 'f', 7)) : QVariant(val);
    };

    switch (index.column()) {
    case ColId:
        return req.id;
    case ColMac:
        return req.macAddress;
    case ColLat:
        return formatCoord(req.latitude);
    case ColLon:
        return formatCoord(req.longitude);
    case ColNLat:
        return formatCoord(req.nLatitude);
    case ColNLon:
        return formatCoord(req.nLongitude);
    case ColTime:
        return req.createdAt.toLocalTime().toString("yyyy-MM-dd HH:mm:ss");
    default: return QVariant();
    }
}

QVariant SuccessTableModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal){
        return QVariant();
    }
    switch (section) {
    case ColId: return QStringLiteral("ID");
    case ColMac: return QStringLiteral("MAC-адрес");
    case ColLat: return QStringLiteral("Широта");
    case ColLon: return QStringLiteral("Долгота");
    case ColNLat: return QStringLiteral("Доп. широта");
    case ColNLon: return QStringLiteral("Доп. долгота");
    case ColTime: return QStringLiteral("Время");
    default: return QVariant();
    }
}

void SuccessTableModel::setRequests(const QVector<SuccessRequest>& requests) {
    beginResetModel();
    _requests=requests;
    endResetModel();

}