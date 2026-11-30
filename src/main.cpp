#include "ui/wifilocator.h"

#include "settings.h"
#include <QApplication>
#include <QLocale>
#include <QDir>
#include <QLineEdit>
#include <QStandardPaths>
#include <config/logger.h>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QCoreApplication::setOrganizationName("Oleg");
    QCoreApplication::setApplicationName("WiFiLocator");
    const QString appDir = QCoreApplication::applicationDirPath();

    const QString logPath = QDir(appDir).filePath("app.log");
    Logger logger(logPath);
    logger.log(LogCategory::Info, "Приложение запущено");

    const QString settingsPath = appDir + QDir::separator() + "settings.ini";
    Settings settings(settingsPath);

    WiFiLocator w;
    w.show();

    return QApplication::exec();
}
