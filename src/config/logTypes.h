#ifndef LOGTYPES_H
#define LOGTYPES_H
#include <QMetaType>
#include <QString>



enum class LogCategory {
    Info,
    Success,
    ApiError,
    NetworkError,
    DatabaseError
};

Q_DECLARE_METATYPE(LogCategory)

inline QString logCategoryToString(LogCategory category) {
    switch (category) {
    case LogCategory::Info:          return "INFO";
    case LogCategory::Success:       return "SUCCESS";
    case LogCategory::ApiError:      return "API_ERROR";
    case LogCategory::NetworkError:  return "NET_ERROR";
    case LogCategory::DatabaseError: return "DB_ERROR";
    }
    return "INFO";
}

#endif // LOGTYPES_H