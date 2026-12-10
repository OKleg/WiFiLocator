
#include "Settings.h"
#include <QCoreApplication>
#include <QDir>
#include <QDebug>
#include <QFile>

//...
//TODO: Не забыть добавить API
//...

Settings::Settings(const QString& settingFilePath) {
    //QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation) + "/settings.ini"
    //QString settingsPath = QCoreApplication::applicationDirPath() + QDir::separator() + "settings.ini";
    QFileInfo fileInfo(settingFilePath);
    QSettings settings=QSettings(settingFilePath,QSettings::IniFormat);
    if (!fileInfo.exists()){
        createDefaultSettings(settings);
    }
    loadSettings(settings);
}


void Settings::loadSettings(QSettings &settings){

    settings.beginGroup("Database");
    _db.host = settings.value("host", "localhost").toString();
    _db.port = settings.value("port", 5432).toInt();
    _db.databaseName = settings.value("databaseName", "wifi_locator").toString();
    _db.user = settings.value("user", "postgres").toString();
    _db.password = settings.value("password").toString();
    _db.refreshIntervalMs = settings.value("refreshIntervalMs", 5000).toInt();
    settings.endGroup();

    settings.beginGroup("Api");
    //...
    //TODO API KEY
    //...
    _api.apiKey = settings.value("apiKey", "").toString();

    _api.oldBaseUrl = settings.value("oldBaseUrl", "https://api.lbs.yandex.net/cellid_location/").toString();
    _api.baseUrl = settings.value("baseUrl", "https://locator.api.maps.yandex.ru/v1/locate").toString();

    int requestTimeoutMs = settings.value("requestTimeoutMs", 10000).toInt();
    _api.requestTimeoutMs = requestTimeoutMs>0? requestTimeoutMs : 5000;
    settings.endGroup();

    qInfo() << "Конфигурация загружена";

}

void Settings::createDefaultSettings(QSettings &settings){
    qInfo() << "файл отсутствует, приложение генерирует его со значениями по умолчанию";

    settings.beginGroup("Database");
    settings.setValue("host", _db.host);
    settings.setValue("port", _db.port);
    settings.setValue("databaseName", _db.databaseName);
    settings.setValue("user", _db.user);
    settings.setValue("password", _db.password);
    settings.setValue("refreshIntervalMs", _db.refreshIntervalMs);
    settings.endGroup();

    settings.beginGroup("Api");
    settings.setValue("requestTimeoutMs", _api.requestTimeoutMs);
    settings.setValue("oldBaseUrl", _api.oldBaseUrl);
    settings.setValue("baseUrl", _api.baseUrl);
    //...
    //TODO: API_KRY
    //...
    settings.setValue("apiKey", _api.apiKey);
    settings.endGroup();

    settings.sync();
}

