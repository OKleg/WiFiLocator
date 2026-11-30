#ifndef SETTINGS_H
#define SETTINGS_H

#include <QString>
#include <QSettings>
#include "dbSettings.h"

// in dbSettings.h
// struct DbSettings {
//     QString host="";
//     int port=;
//     QString databaseName="";
//     QString user="";
//     QString password="";
// };

struct ApiSettings {
    QString baseUrl = "https://yandex.net";
    QString apiKey = "";
    int requestTimeoutMs = 10000;
};

struct AppSettings {
    int refreshIntervalMs;
    DbSettings db;
    ApiSettings api;
};


class Settings
{
public:

    Settings(const QString& settingFilePath);
    ~Settings() = default;
    AppSettings app() const { return _appSettings; }
private:
    Settings(const Settings&) = delete;
    Settings& operator=(const Settings&) = delete;

    void loadSettings(QSettings &settings);
    void createDefaultSettings(QSettings &settings);
    AppSettings _appSettings;

};

#endif // SETTINGS_H
