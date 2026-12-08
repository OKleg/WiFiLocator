#ifndef FAILEDTABLEMODEL_H
#define FAILEDTABLEMODEL_H

#include <QVector>
#include <QAbstractTableModel>
#include "data/db/types/FailedRequest.h"
class FailedTableModel : public QAbstractTableModel {
    Q_OBJECT
public:
    enum Column {
        ColId = 0,
        ColMac,
        ColErrorCode,
        ColErrorMessage,
        ColTime,
        ColumnCount
    };
    explicit FailedTableModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
public slots:
    void setRequests(const QVector<FailedRequest>& requests);
private:
    QVector<FailedRequest> _requests;
};

#endif // FAILEDTABLEMODEL_H
