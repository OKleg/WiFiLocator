#include "ui/wifilocator.h"


#include <QApplication>
#include <QLocale>
#include <QDir>
#include <QLineEdit>
#include <QStandardPaths>

#include "Settings.h"
#include "config/Logger.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QCoreApplication::setOrganizationName("Oleg");
    QCoreApplication::setApplicationName("WiFiLocator");
    const QString appDir = QCoreApplication::applicationDirPath();

    const QString logPath = QDir(appDir).filePath("app.log");
    qRegisterMetaType<LogCategory>("LogCategory");
    Logger logger(logPath);


    const QString settingsPath = appDir + QDir::separator() + "settings.ini";
    Settings settings(settingsPath);




    // createConnection(settings.app().db);

    logger.log(LogCategory::Info, "Приложение запущено");
    WiFiLocator w;
    w.show();

    return QApplication::exec();
}
