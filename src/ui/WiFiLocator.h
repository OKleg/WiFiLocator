#ifndef WIFILOCATOR_H
#define WIFILOCATOR_H

#include <QMainWindow>
#include "data/api/LocatorClient.h"
#include "data/models/SuccessTableModel.h"
#include "data/models/FailedTableModel.h"
#include <QSortFilterProxyModel>

QT_BEGIN_NAMESPACE
namespace Ui {
class WiFiLocator;
}
QT_END_NAMESPACE

class WiFiLocator : public QMainWindow
{
    Q_OBJECT

public:
    explicit WiFiLocator(LocatorClient* locatorClient, QWidget *parent = nullptr);
    ~WiFiLocator() override;
    SuccessTableModel* successModel();
    FailedTableModel* failedModel();


public slots:
    void updateDbStatus(bool connected);
private slots:
    void onMacTextChanged();
    void onSearchClicked();
    void onTableModeChanged(int index);
    void onExportCsvClicked();

private:
    LocatorClient* _locatorClient = nullptr;
    SuccessTableModel _successModel;
    FailedTableModel _failedModel;
    QSortFilterProxyModel _proxyModel ;

    bool _isRequestSent = false;

    Ui::WiFiLocator *ui;
};

#endif // WIFILOCATOR_H
