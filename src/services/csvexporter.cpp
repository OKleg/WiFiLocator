#include "services/csvexporter.h"
#include <QFile>
#include <QTextStream>

namespace {
QString escapeString(const QString &str){
    QString res = str;
    if (res.contains(";") || res.contains('"') || res.contains('\n') || res.contains('\r')) {
        res.replace('"', QStringLiteral("\"\""));
        res = '"' + res + '"';
    }
    return res;
}

}
namespace CsvExporter {
    bool exportCsv(QAbstractItemModel* model, const QString& filePath, QString* errorMsg){

        if (!model) {
            if (errorMsg) *errorMsg = QStringLiteral("Модель данных не задана.");
            return false;
        }

        QFile csvFile(filePath);
        if (csvFile.open(QIODevice::WriteOnly | QIODevice::Text)){
            QTextStream textStream( &csvFile );
            QStringList stringList;
            textStream.setCodec("UTF-8");
            textStream.setGenerateByteOrderMark(true);
            const int rows = model->rowCount();
            const int cols = model->columnCount();

            for (int column = 0; column < cols; column++)
            {
                QString text =escapeString(model->headerData(column, Qt::Horizontal, Qt::DisplayRole).toString());
                stringList.append(text);
            }
            textStream << stringList.join( ';' )+"\n";

            for( int row = 0; row < rows; row++ ){
                stringList.clear();
                for( int column = 0; column < cols; column++ )
                {
                    QString text = model->data(model->index(row, column), Qt::DisplayRole).toString();
                    stringList << escapeString(text);
                }
                textStream << stringList.join( ';' )+"\n";
            }
            csvFile.close();
            return true;
        } else if (errorMsg) *errorMsg = csvFile.errorString();


        return false;
    }
}
