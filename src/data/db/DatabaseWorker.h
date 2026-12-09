#ifndef DATABASEWORKER_H
#define DATABASEWORKER_H

#include <QObject>
#include <QTimer>

#include "config/types/DbSettings.h"
#include "data/db/types/SuccessRequest.h"
#include "data/db/types/FailedRequest.h"
#include "config/LogTypes.h"

class DatabaseWorker : public QObject
{
    Q_OBJECT
public:
    const int MAX_READ_RECORDS = 100;

    explicit DatabaseWorker(const DbSettings& sbSettings, QObject* parent = nullptr);
    ~DatabaseWorker() override;

public slots:
    void initialize();
    void shutdown();
    void saveSuccess(const QString& mac, double lat, double lon, double nLat, double nLon);
    void saveFailure(const QString& mac, const QString& errorCode, const QString& errorMessage);
    void fetchAllTables();
signals:
    void connectionStateChanged(bool connected);
    void successRecordsLoaded(const QVector<SuccessRequest>& records);
    void failedRecordsLoaded(const QVector<FailedRequest>& records);
    void logMessage(LogCategory category, const QString& message);
private:
    bool createDatabase();
    bool ensureConnected();
    bool createTables();
    void setConnected(bool state);

    DbSettings _dbSettings;
    QString _connectionName = "pg_connection";
    QTimer _timer{this};
    bool _connected = false;
    bool _tableIsCreated = false;
};

#endif // DATABASEWORKER_H
