cmake_minimum_required(VERSION 3.16)

project(MAC2Loc VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt5 REQUIRED COMPONENTS Network Widgets Sql)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Network Widgets Sql)
find_package(PostgreSQL REQUIRED)

# set(TS_FILES MAC2Loc_ru_KZ.ts)

set(PROJECT_SOURCES
        src/main.cpp
        src/ui/WiFiLocator.cpp
        src/ui/WiFiLocator.h
        src/ui/WiFiLocator.ui
        ${TS_FILES}
)

add_executable(MAC2Loc ${PROJECT_SOURCES}
    src/Settings.h src/Settings.cpp
    src/config/LogTypes.h src/config/Logger.h src/config/Logger.cpp
    src/data/db/types/SuccessRequest.h src/data/db/types/FailedRequest.h
    src/data/db/DatabaseWorker.h src/data/db/DatabaseWorker.cpp
    src/config/types/ApiSettings.h src/config/types/DbSettings.h
    src/data/api/LocatorClient.h src/data/api/LocatorClient.cpp
    src/data/models/SuccessTableModel.h src/data/models/FailedTableModel.h
    src/data/models/SuccessTableModel.cpp src/data/models/FailedTableModel.cpp
    src/services/CsvExporter.h src/services/CsvExporter.cpp
    README.md
)

target_link_libraries(MAC2Loc PRIVATE Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Sql ${PostgreSQL_LIBRARIES}
    Qt5::Network)

target_include_directories(${PROJECT_NAME} PRIVATE src)

target_include_directories(MAC2Loc PRIVATE ${PostgreSQL_INCLUDE_DIRS})

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.MAC2Loc)
endif()
set_target_properties(MAC2Loc PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS MAC2Loc
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(MAC2Loc)
endif()
