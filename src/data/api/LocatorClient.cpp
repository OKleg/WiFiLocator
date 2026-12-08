#include "LocatorClient.h"

#include <QNetworkReply>
#include <QNetworkRequest>

#include <QRegularExpression>
#include <QUrlQuery>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>

LocatorClient::LocatorClient(const ApiSettings &apiSettings, QObject *parent)
    : QObject(parent), _apiSettings(apiSettings)
{
    _networkManager = new QNetworkAccessManager(this);
}

QString LocatorClient::normalizeMAC(QString mac){
    static const QRegularExpression nonHexRegex("[^a-fA-F0-9]");
    return mac.remove(nonHexRegex).toUpper();
}

void LocatorClient::requestLocation(const QString &macAddress, int signalStrength){
    QString mac = normalizeMAC(macAddress);

    if (mac.length() != 12) {
        emit requestFailed(macAddress, "400", "Неверный формат MAC-адреса");
        return;
    }

    QUrl url(_apiSettings.baseUrl);
    QUrlQuery query;
    //old query
    //query.addQueryItem("wifinetworks", QString("%1:%2").arg(mac).arg(signalStrength));

    //new query
    query.addQueryItem("apikey", _apiSettings.apiKey);
    url.setQuery(query);

    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setTransferTimeout(_apiSettings.requestTimeoutMs);

    QByteArray payload = serializePayload(mac,signalStrength);

    emit requestStarted();
    //QNetworkReply* reply = _networkManager->get(request); // old api
    QNetworkReply* reply = _networkManager->post(request, payload);
    QObject::connect(reply, &QNetworkReply::finished, this, [this, macAddress, reply](){

        emit requestFinished();

        if (reply->error()  != QNetworkReply::NoError){
            emit logMessage(LogCategory::NetworkError,reply->errorString());
            emit requestFailed(macAddress, QString::number(reply->error()), reply->errorString());
        } else {
            QByteArray data = reply->readAll();
            parseXmlResponse(macAddress, data);
        }
        reply->deleteLater();
    });

}

QByteArray LocatorClient::serializePayload(const QString &mac, int signalStrength ){

    QJsonObject wifiObj;
    wifiObj["bssid"] = mac;
    wifiObj["signal_strength"] = signalStrength;

    QJsonArray wifiArray;
    wifiArray.append(wifiObj);

    QJsonObject rootObj;
    rootObj["wifi"] = wifiArray;

    QByteArray payload = QJsonDocument(rootObj).toJson(QJsonDocument::Compact);

    return payload;
}
//old Api
void LocatorClient::parseXmlResponse(const QString &mac, const QByteArray &data) {

}

void LocatorClient::parseJsonResponse(const QString &mac, const QByteArray &data) {
    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(data, &parseError);
}







