#include "LocatorClient.h"

#include <QNetworkReply>
#include <QNetworkRequest>
#include <QXmlStreamReader>
#include <QRegularExpression>
#include <QUrlQuery>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QDebug>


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
    qInfo() << QString("Выполняется requestLocation %1:%2").arg(mac).arg(signalStrength);
    bool useNewJsonApi = !_apiSettings.apiKey.isEmpty();
    QUrl url(useNewJsonApi ? _apiSettings.baseUrl : _apiSettings.oldBaseUrl);
    QUrlQuery query;
    if (useNewJsonApi){
        query.addQueryItem("apikey", _apiSettings.apiKey);
    } else {
        query.addQueryItem("wifinetworks", QString("%1:%2").arg(mac).arg(signalStrength));
    }
    url.setQuery(query);
    QNetworkRequest request(url);
    request.setTransferTimeout(_apiSettings.requestTimeoutMs);


    emit requestStarted();
    QNetworkReply* reply = nullptr;

    if (useNewJsonApi){
        request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
        reply = _networkManager->post(request, serializePayload(mac, signalStrength));
    }
    else {
        reply = _networkManager->get(request);
    }

    QObject::connect(reply, &QNetworkReply::finished, this, [this, macAddress, useNewJsonApi, reply](){
        emit requestFinished();
        int httpStatus = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        QByteArray data = reply->readAll();

        if (reply->error()  != QNetworkReply::NoError){

            QString errorMsg = QString::fromUtf8(data);
            qInfo() << "reply->error()  != QNetworkReply::NoError  ---> " + errorMsg;
            if (httpStatus>0) {
                emit logMessage(LogCategory::ApiError,reply->errorString() + "\n" + errorMsg);
                emit requestFailed(macAddress, QString::number(httpStatus), errorMsg.trimmed().isEmpty() ? reply->errorString(): errorMsg);
            } else {
                emit logMessage(LogCategory::NetworkError,reply->errorString());
                emit requestFailed(macAddress, QString::number(reply->error()), reply->errorString());
            }

        } else {
            qInfo() << "QNetworkReply::NoError \n ";
            if (useNewJsonApi) {
                qInfo() << "use parseJsonResponse, JSON";
                parseJsonResponse(macAddress, data);
            } else {
                qInfo() << "use parseXmlResponse, XML";
                parseXmlResponse(macAddress, data);
            }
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
     QXmlStreamReader xml(data);

     while (!xml.atEnd() && !xml.hasError()) {
         if (xml.readNext() != QXmlStreamReader::StartElement) {
             continue;
         }
         if (xml.name() == "coordinates") {
             QXmlStreamAttributes attrs = xml.attributes();
             bool okLat = false, okLon = false;
             double lat = attrs.value("latitude").toDouble(&okLat);
             double lon = attrs.value("longitude").toDouble(&okLon);
             if (!okLat || !okLon) {
                 emit logMessage(LogCategory::ApiError, "Некорректные координаты в ответе API для " + mac);
                 emit requestFailed(mac, "INVALID_COORDS", "Некорректные координаты в ответе");
                 return;
             }
             bool okNLat = false, okNLon = false;
             double nLat = attrs.value("nlatitude").toDouble(&okNLat);
             double nLon = attrs.value("nlongitude").toDouble(&okNLon);

             emit logMessage(LogCategory::Success, mac+";"+lat+";"+lon+";"+nLat+";"+nLon);
             emit locationFound(mac, lat, lon, okNLat ? nLat : qQNaN(), okNLon ? nLon : qQNaN());
             return;
         }
         if (xml.name() == "error") {
             QString code = xml.attributes().value("code").toString();
             QString msg = xml.readElementText().trimmed();
             emit logMessage(LogCategory::ApiError, QString("Ошибка API (%1): %2").arg(code, msg));
             emit requestFailed(mac, code.isEmpty() ? "API_ERROR" : code, msg);
             return;
         }
         QString err = xml.hasError() ? xml.errorString() : "Пустой или неизвестный XML-ответ";
         emit logMessage(LogCategory::ApiError, err);
         emit requestFailed(mac, "XML_ERROR", err);
     }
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
        emit logMessage(LogCategory::ApiError, parseError.errorString());
        emit requestFailed(mac, "PARSE_ERROR", parseError.errorString());
        return;
    }
    if(doc.isObject()) {
        QJsonObject obj = doc.object();

        if (obj.contains("location") && obj.value("location").toObject().contains("point") ) {
            QJsonObject point = obj.value("location").toObject().value("point").toObject();
             double lat =  point.value("lat").toDouble(qQNaN());
            double lon = point.value("lon").toDouble(qQNaN()) ;
            if (!qIsFinite(lat) || !qIsFinite(lon)) {
                emit logMessage(LogCategory::ApiError, "Отсутствуют координаты в ответе API на" + mac);
                emit requestFailed(mac, "INVALID_COORDS", "нет координат в ответе");
                return;
            }
            emit logMessage(LogCategory::Success, mac +";"+lat +";"+lon);
            emit locationFound(mac,lat,lon);
        } else emit requestFailed(mac, "EMPTY_RESPONSE", "Пустой ответ");
    }

}
