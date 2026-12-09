#ifndef CSVEXPORTER_H
#define CSVEXPORTER_H

#include <QAbstractItemModel>
#include<QString>


class CsvExporter
{
public:
   CsvExporter() = delete;

    static bool exportCsv(QAbstractItemModel* model, const QString& filePath, QString* errorMsg = nullptr);
private:
   static QString escapeString(const QString &str);
};

#endif // CSVEXPORTER_H
