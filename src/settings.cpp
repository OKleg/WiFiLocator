
#include "settings.h"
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
    _appSettings.db.host = settings.value("host", "localhost").toString();
    _appSettings.db.port = settings.value("port", 5432).toInt();
    _appSettings.db.databaseName = settings.value("databaseName", "wifi_locator").toString();
    _appSettings.db.user = settings.value("user", "postgres").toString();
    _appSettings.db.password = settings.value("password").toString();
    settings.endGroup();


    settings.beginGroup("App");
    _appSettings.refreshIntervalMs = settings.value("refreshIntervalMs", 5000).toInt();
    _appSettings.api.requestTimeoutMs = settings.value("requestTimeoutMs", 10000).toInt();
    //...
    //TODO API KEY
    //...
    _appSettings.api.apiKey = settings.value("ApiKey", "...").toString();
    settings.endGroup();

    qInfo() << "Конфигурация загружена";

}

void Settings::createDefaultSettings(QSettings &settings){
    qInfo() << "файл отсутствует, приложение генерирует его со значениями по умолчанию";

    settings.beginGroup("Database");
    settings.setValue("host", _appSettings.db.host);
    settings.setValue("port", _appSettings.db.port);
    settings.setValue("databaseName", _appSettings.db.databaseName);
    settings.setValue("user", _appSettings.db.user);
    settings.setValue("password", _appSettings.db.password);
    settings.endGroup();

    settings.beginGroup("App");
    settings.setValue("refreshIntervalMs", _appSettings.refreshIntervalMs);
    settings.setValue("requestTimeoutMs", _appSettings.api.requestTimeoutMs);
    //...
    //TODO: API_KRY
    //...
    settings.setValue("apiKey", _appSettings.api.apiKey);
    settings.endGroup();

    settings.sync();
}

