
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
    settings.endGroup();


    settings.beginGroup("App");
    _db.refreshIntervalMs = settings.value("refreshIntervalMs", 5000).toInt();
    _api.requestTimeoutMs = settings.value("requestTimeoutMs", 10000).toInt();
    //...
    //TODO API KEY
    //...
    _api.apiKey = settings.value("ApiKey", "...").toString();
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
    settings.endGroup();

    settings.beginGroup("App");
    settings.setValue("refreshIntervalMs", _db.refreshIntervalMs);
    settings.setValue("requestTimeoutMs", _api.requestTimeoutMs);
    //...
    //TODO: API_KRY
    //...
    settings.setValue("apiKey", _api.apiKey);
    settings.endGroup();

    settings.sync();
}

