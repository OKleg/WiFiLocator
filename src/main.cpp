
#include "Settings.h"
#include "config/Logger.h"
#include "data/api/LocatorClient.h"
#include "data/db/DatabaseWorker.h"
#include "data/db/types/FailedRequest.h"
#include "data/db/types/SuccessRequest.h"
#include "ui/WiFiLocator.h"

#include <QApplication>
#include <QDir>
#include <QThread>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QCoreApplication::setOrganizationName("Oleg");
    QCoreApplication::setApplicationName("WiFiLocator");

    qRegisterMetaType<LogCategory>("LogCategory");
    qRegisterMetaType<SuccessRequest>("SuccessRequest");
    qRegisterMetaType<FailedRequest>("FailedRequest");
    qRegisterMetaType<QVector<SuccessRequest>>("QVector<SuccessRequest>");
    qRegisterMetaType<QVector<FailedRequest>>("QVector<FailedRequest>");

    const QString appDir = QCoreApplication::applicationDirPath();
    const QString logPath = QDir(appDir).filePath("app.log");
    Logger logger(logPath);

    const QString settingsPath = appDir + QDir::separator() + "settings.ini";
    Settings settings(settingsPath);

    LocatorClient locatorClient(settings.api());
    WiFiLocator window(&locatorClient);

    QThread dbThread;
    DatabaseWorker *dbWorker = new DatabaseWorker(settings.db());
    dbWorker->moveToThread(&dbThread);

    QObject::connect(&dbThread, &QThread::started, dbWorker, &DatabaseWorker::initialize);
    QObject::connect(&dbThread, &QThread::finished,dbWorker, &DatabaseWorker::shutdown, Qt::DirectConnection);
    QObject::connect(&dbThread,&QThread::finished,dbWorker, &QObject::deleteLater);

    QObject::connect(&locatorClient, &LocatorClient::logMessage, &logger, &Logger::log);
    QObject::connect(&locatorClient, &LocatorClient::locationFound, dbWorker, &DatabaseWorker::saveSuccess);
    QObject::connect(&locatorClient, &LocatorClient::requestFailed, dbWorker, &DatabaseWorker::saveFailure);

    QObject::connect(dbWorker, &DatabaseWorker::logMessage, &logger, &Logger::log);
    QObject::connect(dbWorker, &DatabaseWorker::connectionStateChanged, &window, &WiFiLocator::updateDbStatus);
    QObject::connect(dbWorker, &DatabaseWorker::successRecordsLoaded, window.successModel(), &SuccessTableModel::setRequests);
    QObject::connect(dbWorker, &DatabaseWorker::failedRecordsLoaded, window.failedModel(), &FailedTableModel::setRequests);

    dbThread.start();
    logger.log(LogCategory::Info, "Приложение запущено");
    window.show();
    int exitCode = a.exec();
    dbThread.quit();
    dbThread.wait();
    return exitCode;
}
