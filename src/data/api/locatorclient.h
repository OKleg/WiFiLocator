#ifndef LOCATORCLIENT_H
#define LOCATORCLIENT_H

#include <QObject>
#include "Settings.h"
class LocatorClient : public QObject{
    Q_OBJECT
public:
    explicit LocatorClient(const DbSettings& sbSettings, QObject* parent = nullptr);
public slots:

signals:

private:

};


#endif // LOCATORCLIENT_H
