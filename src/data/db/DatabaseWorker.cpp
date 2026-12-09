#include "data/db/DatabaseWorker.h"

#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
#include <QtNumeric>


DatabaseWorker::DatabaseWorker(const DbSettings& dbSettings, QObject* parent): QObject(parent), _dbSettings(dbSettings) {
    static int counter = 0;
    _connectionName = QString("pg_conn_%1").arg(++counter);
    _timer.setInterval(dbSettings.refreshIntervalMs);
    connect(&_timer, &QTimer::timeout, this, &DatabaseWorker::fetchAllTables);
}

DatabaseWorker::~DatabaseWorker(){
    shutdown();
}

void DatabaseWorker::shutdown() {
    _timer.stop();
    if (QSqlDatabase::contains(_connectionName)) {
        {
            QSqlDatabase db = QSqlDatabase::database(_connectionName, false);
            if (db.isOpen()) {
                db.close();
            }
        }
        QSqlDatabase::removeDatabase(_connectionName);
    }
    setConnected(false);
    _tableIsCreated = false;
}

void DatabaseWorker::initialize() {
    if (ensureConnected()) {
        fetchAllTables();
    }
    _timer.start();
}
void DatabaseWorker::setConnected(bool state){
    if (_connected != state) {
        _connected = state;
        emit connectionStateChanged(state);
    }
}

bool DatabaseWorker::ensureConnected(){
    QSqlDatabase db;
    if (QSqlDatabase::contains(_connectionName)) {
        db = QSqlDatabase::database(_connectionName, false);
        if (db.isOpen()){
            bool alive = false;
            {
                QSqlQuery ping(db);
                alive = ping.exec("SELECT 1");
            }
            if (alive) {
                return true;
            }
            db.close();
            _tableIsCreated = false;
            setConnected(false);
        }
    } else {
        db = QSqlDatabase::addDatabase("QPSQL", _connectionName);
        db.setHostName(_dbSettings.host);
        db.setPort(_dbSettings.port);
        db.setDatabaseName(_dbSettings.databaseName);
        db.setUserName(_dbSettings.user);
        db.setPassword(_dbSettings.password);
        db.setConnectOptions("connect_timeout=3");
     }

    if (!db.open()) {
         bool dbNotFound = db.lastError().nativeErrorCode() == "3D000"
            || db.lastError().text().contains("does not exist") || db.lastError().text().contains("не существует");
        if (!dbNotFound || !createDatabase() || !db.open()) {
            setConnected(false);
            emit logMessage(LogCategory::DatabaseError, "Ошибка подключения к БД: " + db.lastError().text());
            return false;
        }
    }

    if (!_connected) {
        setConnected(true);
        emit logMessage(LogCategory::Info, "Подключено к PostgreSQL");
    }

    return createTables();
}

bool DatabaseWorker::createDatabase() {
    QString tempConn = _connectionName + "_init";
    bool created = false;
    {
        QSqlDatabase adminDb = QSqlDatabase::addDatabase("QPSQL", tempConn);
        adminDb.setHostName(_dbSettings.host);
        adminDb.setPort(_dbSettings.port);
        adminDb.setDatabaseName("postgres");
        adminDb.setUserName(_dbSettings.user);
        adminDb.setPassword(_dbSettings.password);

        adminDb.setConnectOptions("connect_timeout=3");

        if (!adminDb.open()) {
            return false;
        }
        QSqlQuery query(adminDb);
        query.prepare("SELECT 1 FROM pg_database WHERE datname = :name");
        query.bindValue(":name", _dbSettings.databaseName);

        if (query.exec() && !query.next()) {
            QString safeName = _dbSettings.databaseName;
            safeName.replace("\"", "\"\"");

            if (query.exec(QString("CREATE DATABASE \"%1\"").arg(safeName))) {
                emit logMessage(LogCategory::Info, "Создана новая БД: " + _dbSettings.databaseName);
                created = true;
            } else {
                emit logMessage(LogCategory::DatabaseError, "Не удалось создать БД: " + query.lastError().text());
            }
        }
        adminDb.close();
    }
    QSqlDatabase::removeDatabase(tempConn);
    return created;
}

bool DatabaseWorker::createTables(){
    if (_tableIsCreated){
        return true;
    }
    QSqlQuery query(QSqlDatabase::database(_connectionName,false));
    QString sqlSuccess = R"(
        CREATE TABLE IF NOT EXISTS successful_requests (
            id SERIAL PRIMARY KEY,
            created_at TIMESTAMPTZ NOT NULL DEFAULT NOW(),
            mac_address macaddr NOT NULL,
            latitude DOUBLE PRECISION NOT NULL,
            longitude DOUBLE PRECISION NOT NULL,
            nlatitude DOUBLE PRECISION,
            nlongitude DOUBLE PRECISION
        )
    )";

    QString sqlFailed = R"(
        CREATE TABLE IF NOT EXISTS failed_requests (
            id SERIAL PRIMARY KEY,
            created_at TIMESTAMPTZ NOT NULL DEFAULT NOW(),
            mac_address macaddr NOT NULL,
            error_code VARCHAR(64),
            error_message TEXT
        )
    )";

    if (!query.exec(sqlSuccess) || !query.exec(sqlFailed)) {
        emit logMessage(LogCategory::DatabaseError, "Не удалось создать таблицы: " + query.lastError().text());
        return false;
    }

    _tableIsCreated = true;
    return true;
}

void DatabaseWorker::saveSuccess(const QString& mac, double lat, double lon, double nLat, double nLon){
    if (!ensureConnected()){
        return;
    }
    QSqlQuery query(QSqlDatabase::database(_connectionName,false));
    query.prepare(R"(
        INSERT INTO successful_requests (mac_address, latitude, longitude, nlatitude, nlongitude)
        VALUES (CAST (:mac AS macaddr), :lat, :lon, :nlat, :nlon)
)");

    bool hasNCoords = qIsFinite(nLat) && qIsFinite(nLon) && (nLat != 0.0 || nLon != 0.0);

    query.bindValue(":mac", mac.trimmed().toUpper());
    query.bindValue(":lat", lat);
    query.bindValue(":lon", lon);
    query.bindValue(":nlat",hasNCoords ? QVariant(nLat) : QVariant(QVariant::Double));
    query.bindValue(":nlon", hasNCoords ? QVariant(nLon) : QVariant(QVariant::Double));
    if (!query.exec()){
        emit logMessage(LogCategory::DatabaseError, "ошибка сохранения в successful_requests: " + query.lastError().text());
        return;
    }
    emit logMessage(LogCategory::Info, "сохранение в successful_requests: " + mac);
    fetchAllTables();
}

void DatabaseWorker::saveFailure(const QString& mac, const QString& errorCode, const QString& errorMessage){
    if (!ensureConnected()){
        return;
    }
    QSqlQuery query(QSqlDatabase::database(_connectionName,false));
    query.prepare(R"(
        INSERT INTO failed_requests (mac_address, error_code, error_message)
        VALUES (CAST(:mac AS macaddr), :code, :msg)
)");

    query.bindValue(":mac", mac.trimmed().toUpper());
    query.bindValue(":code", errorCode.trimmed().left(64));
    query.bindValue(":msg", errorMessage.left(512));
    if (!query.exec()) {
        emit logMessage(LogCategory::DatabaseError, "ошибка записи в failed_requests: " + query.lastError().text());
        return;
    }
    emit logMessage(LogCategory::Info, "сохранена ошибка запроса: " + mac);
    fetchAllTables();
}


void DatabaseWorker::fetchAllTables(){
    if (!ensureConnected()){
        return;
    }
    QSqlDatabase db = QSqlDatabase::database(_connectionName, false);
    QSqlQuery  query(db);

    QString sqlSuccess = QString("SELECT id, UPPER(mac_address::text), latitude, longitude, nlatitude, nlongitude, created_at"
                                 " FROM successful_requests ORDER BY id DESC LIMIT %1").arg(MAX_READ_RECORDS);

    if(query.exec(sqlSuccess)){
        QVector<SuccessRequest> list_reqs;
        while (query.next()){
            SuccessRequest req;
            req.id = query.value(0).toLongLong();
            req.macAddress =query.value(1).toString();
            req.latitude =query.value(2).isNull() ? 0.0 : query.value(2).toDouble();
            req.longitude =query.value(3).isNull() ? 0.0 : query.value(3).toDouble();
            req.nLatitude =query.value(4).isNull() ? qQNaN() : query.value(4).toDouble();
            req.nLongitude =query.value(5).isNull() ? qQNaN() : query.value(5).toDouble();
            req.createdAt = query.value(6).toDateTime();
            list_reqs.append(req);
        }
        emit successRecordsLoaded(list_reqs);
        } else {
            emit logMessage(LogCategory::DatabaseError, "Ошибка чтения successful_requests: " + query.lastError().text());
        }
        QString sqlFailed = QString("SELECT id, UPPER(mac_address::text), error_code, error_message, created_at "
                                    "FROM failed_requests ORDER BY id DESC LIMIT %1").arg(MAX_READ_RECORDS);
    if (query.exec(sqlFailed)) {
        QVector<FailedRequest> list_req;
        while (query.next()) {
            FailedRequest req;
            req.id = query.value(0).toLongLong();
            req.macAddress = query.value(1).toString();
            req.errorCode = query.value(2).toString();
            req.errorMessage = query.value(3).toString();
            req.createdAt = query.value(4).toDateTime();
            list_req.append(req);
        }
        emit failedRecordsLoaded(list_req);
    } else {
        emit logMessage(LogCategory::DatabaseError, "Ошибка чтения failed_requests: " + query.lastError().text());
    }
}






























