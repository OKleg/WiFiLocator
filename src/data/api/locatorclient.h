#ifndef LOCATORCLIENT_H
#define LOCATORCLIENT_H

#include <QByteArray>
#include <QNetworkAccessManager>
#include <QObject>
#include <QString>
#include <QtNumeric>
#include "config/LogTypes.h"
#include "config/types/ApiSettings.h"


class LocatorClient : public QObject
{
    Q_OBJECT
public:
    explicit LocatorClient(const ApiSettings &apiSettings, QObject *parent = nullptr);

public slots:
    void requestLocation(const QString &macAddress, int signalStrength = -50);
signals:
    void requestStarted();
    void requestFinished();

    void locationFound(const QString &mac, double lat, double lon, double nLat= qQNaN(), double nLon= qQNaN());
    void requestFailed(const QString &mac, const QString &errorCode, const QString &errorMessage);

    void logMessage(LogCategory category, const QString &message);

private:
    QNetworkAccessManager *_networkManager = nullptr;
    ApiSettings _apiSettings;
    static QString normalizeMAC(QString mac);
    void parseXmlResponse(const QString &mac, const QByteArray &data);
    void parseJsonResponse(const QString &mac, const QByteArray &data);
    QByteArray serializePayload(const QString &mac, int signalStrength = -30);
};

#endif // LOCATORCLIENT_H
