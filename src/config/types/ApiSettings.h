#ifndef APISETTINGS_H
#define APISETTINGS_H
#include <QString>

struct ApiSettings {
    QString baseUrl = "https://yandex.net";
    QString apiKey = "";
    int requestTimeoutMs = 10000;
};

#endif // APISETTINGS_H
