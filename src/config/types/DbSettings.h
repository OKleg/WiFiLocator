#ifndef DBSETTINGS_H
#define DBSETTINGS_H
#include <QString>

struct DbSettings {
    QString host="localhost";
    int port=5432;
    QString databaseName="wifi_locator";
    QString user="postgres";
    QString password="root";

    int refreshIntervalMs = 5000;
};

#endif // DBSETTINGS_H
