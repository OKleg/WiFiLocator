#ifndef SETTINGS_H
#define SETTINGS_H

#include <QString>
#include <QSettings>
#include "config/types/DbSettings.h"
#include "config/types/ApiSettings.h"

// in dbSettings.h
// struct DbSettings {
//     QString host="";
//     int port=;
//     QString databaseName="";
//     QString user="";
//     QString password="";
//     int refreshIntervalMs=5000;
// };

// struct ApiSettings {
//     QString baseUrl = "https://yandex.net";
//     QString apiKey = "";
//     int requestTimeoutMs = 10000;
// };

struct AppSettings {
    DbSettings db;
    ApiSettings api;
};


class Settings
{
public:

    Settings(const QString& settingFilePath);
    ~Settings() = default;
    DbSettings db() const { return _db; }
    ApiSettings api() const { return _api; }
private:
    Settings(const Settings&) = delete;
    Settings& operator=(const Settings&) = delete;

    void loadSettings(QSettings &settings);
    void createDefaultSettings(QSettings &settings);
    AppSettings _appSettings;
    DbSettings _db;
    ApiSettings _api;
};

#endif // SETTINGS_H
