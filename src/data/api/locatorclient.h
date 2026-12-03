#ifndef LOCATORCLIENT_H
#define LOCATORCLIENT_H

#include <QObject>
#include "config/types/ApiSettings.h"
class LocatorClient : public QObject{
    Q_OBJECT
public:
    explicit LocatorClient(const ApiSettings& apiSettings, QObject* parent = nullptr);
public slots:

signals:

private:

};


#endif // LOCATORCLIENT_H
