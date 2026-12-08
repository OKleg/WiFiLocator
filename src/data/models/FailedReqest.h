#ifndef FAILEDREQUEST_H
#define FAILEDREQUEST_H

#include <QDateTime>
#include <QMetaType>
#include <QString>
#include <QVector>

struct FailedRequest {
    qint64 id = 0;
    QString macAddress;
    QString errorCode;
    QString errorMessage;
    QDateTime createdAt;
};

Q_DECLARE_METATYPE(FailedRequest)
Q_DECLARE_METATYPE(QVector<FailedRequest>)

#endif // FAILEDREQUEST_H
