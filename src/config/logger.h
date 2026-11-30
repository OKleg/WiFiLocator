#ifndef LOGGER_H
#define LOGGER_H

#include "LogTypes.h"
#include <QFile>
#include <QObject>
#include <QString>

class Logger : public QObject {
    Q_OBJECT
public:
    explicit Logger(const QString& logFilePath, QObject* parent = nullptr);
    ~Logger() override;

public slots:
    void log(LogCategory category, const QString& message);

signals:
    void messageLogged(const QString& formattedLine, LogCategory category);

private:
    QFile m_file;
};

#endif // LOGGER_H
