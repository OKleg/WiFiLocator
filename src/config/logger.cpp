#include "logger.h"
#include <QDateTime>
#include <QTextStream>


Logger::Logger(const QString& logFilePath, QObject* parent)
    : QObject(parent), m_file(logFilePath) {
    qRegisterMetaType<LogCategory>("LogCategory");
    m_file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text);
}

Logger::~Logger() {
    if (m_file.isOpen()) {
        m_file.close();
    }
}

void Logger::log(LogCategory category, const QString& message) {
    const QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz");
    const QString formatted = QString("[%1] [%2] %3")
                                  .arg(timestamp, logCategoryToString(category), message);

    if (m_file.isOpen()) {
        QTextStream out(&m_file);
        out.setCodec("UTF-8");
        out << formatted << "\n";
        out.flush();
    }

    emit messageLogged(formatted, category);
}