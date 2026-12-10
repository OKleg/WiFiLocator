#ifndef SERVICES_H
#define SERVICES_H

#include <QAbstractItemModel>
#include<QString>


namespace Services
{
  bool exportCsv(QAbstractItemModel* model, const QString& filePath, QString* errorMsg = nullptr);

};

#endif // SERVICES_H
