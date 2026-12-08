#ifndef SUCCESSTABLEMODEL_H
#define SUCCESSTABLEMODEL_H

#include <QAbstractTableModel>
#include <QVector>
#include "data/db/types/SuccessRequest.h"

class SuccessTableModel : public QAbstractTableModel {
    Q_OBJECT
public:

    enum Column {
        ColId = 0,
        ColMac,
        ColLat,
        ColLon,
        ColNLat,
        ColNLon,
        ColTime,
        ColumnCount
    };

     explicit SuccessTableModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
public slots:
    void setRequests(const QVector<SuccessRequest>& requests);
private:
    QVector<SuccessRequest> _requests;
};

#endif // SUCCESSTABLEMODEL_H
