#ifndef SUCCESSREQUEST_H
#define SUCCESSREQUEST_H

#include <QDateTime>
#include <QMetaType>
#include <QString>
#include <QVector>
#include <QtNumeric>

struct SuccessRequest {
    qint64 id = 0;
    QString macAddress;
    double latitude = qQNaN();
    double longitude = qQNaN();
    double nLatitude = qQNaN();
    double nLongitude = qQNaN();
    QDateTime createdAt;
};

Q_DECLARE_METATYPE(SuccessRequest)
Q_DECLARE_METATYPE(QVector<SuccessRequest>)

#endif // SUCCESSREQUEST_H
