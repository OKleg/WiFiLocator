#ifndef CSVEXPORTER_H
#define CSVEXPORTER_H

#include <QAbstractItemModel>
#include<QString>


namespace CsvExporter
{
  bool exportCsv(QAbstractItemModel* model, const QString& filePath, QString* errorMsg = nullptr);
};

#endif // CSVEXPORTER_H
