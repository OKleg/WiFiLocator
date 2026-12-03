#include "ui/wifilocator.h"

#include "settings.h"
#include <QApplication>
#include <QLocale>
#include <QDir>
#include <QLineEdit>
#include <QStandardPaths>
#include <config/logger.h>
#include <data/databaseworker.h>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QCoreApplication::setOrganizationName("Oleg");
    QCoreApplication::setApplicationName("WiFiLocator");
    const QString appDir = QCoreApplication::applicationDirPath();

    const QString logPath = QDir(appDir).filePath("app.log");
    qRegisterMetaType<LogCategory>("LogCategory");
    Logger logger(logPath);
    logger.log(LogCategory::Info, "Приложение запущено");

    const QString settingsPath = appDir + QDir::separator() + "settings.ini";
    Settings settings(settingsPath);





    // createConnection(settings.app().db);

    WiFiLocator w;
    w.show();

    return QApplication::exec();
}
