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

    //new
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
        int httpStatus = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        QByteArray data = reply->readAll();

        if (reply->error()  != QNetworkReply::NoError){
            QString errorMsg = QString::fromUtf8(data);
            if (httpStatus>0) {
                emit logMessage(LogCategory::ApiError,reply->errorString() + "\n" + errorMsg);
                emit requestFailed(macAddress, QString::number(httpStatus), errorMsg.trimmed().isEmpty() ? reply->errorString(): errorMsg);
            } else {
                emit logMessage(LogCategory::NetworkError,reply->errorString());
                emit requestFailed(macAddress, QString::number(reply->error()), reply->errorString());
            }

        } else {
            //parseXmlResponse(macAddress, data);
            parseJsonResponse(macAddress,data);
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

/*
{
      "location": {
        "point": {
            "lat": 55.75586318969727,
            "lon": 37.61769866943359
        },
        "accuracy": 40
    }
}
*/

void LocatorClient::parseJsonResponse(const QString &mac, const QByteArray &data) {
    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(data, &parseError);
    if (parseError.error  != QJsonParseError::NoError) {
        emit logMessage(LogCategory::ApiError,parseError.errorString());
        emit requestFailed(mac, "PARSE_ERROR", parseError.errorString());
        return;
    }
    if(doc.isObject()) {
        QJsonObject obj = doc.object();

        if (obj.contains("location") && obj.value("location").toObject().contains("point") ) {
            QJsonObject point = obj.value("location").toObject().value("point").toObject(); //coordinates
            //double lat = point.value("lat").isDouble()? point.value("lat").toDouble(): qQNaN();
            double lat = point.value("lat").isDouble()? point.value("lat").toDouble(): qQNaN();//latitude
            double lon = point.value("lon").isDouble()? point.value("lon").toDouble(): qQNaN();//longitude
            if (!qIsFinite(lat) || !qIsFinite(lon)) {
                emit logMessage(LogCategory::ApiError, "Отсутствуют координаты в ответе API на" + mac);
                emit requestFailed(mac, "INVALID_COORDS", "нет координат в ответе");
                return;
            }
            // этих двух в новом апи нет как я понял
            // double nlat = point.value("nlat").isDouble()? point.value("nlat").toDouble(): qQNaN(); //nlatitude
            // double nlon = point.value("nlon").isDouble()? point.value("nlon").toDouble(): qQNaN();//nlongitude

            emit logMessage(LogCategory::Success, mac);
            emit locationFound(mac,lat,lon/*,nlat,nlon*/);
        } else emit requestFailed(mac, "EMPTY_RESPONSE", "Пустой ответ");
    }

}
