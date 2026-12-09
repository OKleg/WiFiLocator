#ifndef APISETTINGS_H
#define APISETTINGS_H
#include <QString>

struct ApiSettings {
    //QString oldBaseUrl = "https://api.lbs.yandex.net/cellid_location/";
    QString baseUrl = "https://locator.api.maps.yandex.ru/v1/locate";
    QString apiKey = "Какой-то ApI KeY Test";
    int requestTimeoutMs = 10000;
    //QString signalStrength = "-30";
};

#endif // APISETTINGS_H
