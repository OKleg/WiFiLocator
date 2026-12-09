#include "ui/WiFiLocator.h"
#include "ui_WiFiLocator.h"

#include "services/csvexporter.h"
#include <QFileDialog>
#include <QHeaderView>
#include <QMessageBox>

WiFiLocator::WiFiLocator(LocatorClient* locatorClient, QWidget *parent)
    : QMainWindow(parent),
    _locatorClient(locatorClient),
    ui(new Ui::WiFiLocator)
{
    ui->setupUi(this);
    ui->macEdit->setInputMask("HH:HH:HH:HH:HH:HH; ");
    ui->searchButton->setEnabled(false);

    _proxyModel.setSourceModel(&_successModel);
    _proxyModel.setFilterCaseSensitivity(Qt::CaseInsensitive);
    _proxyModel.setFilterKeyColumn(-1);
    _proxyModel.setSortRole(Qt::UserRole);

    ui->tableView->setModel(&_proxyModel);
    ui->tableView->setSortingEnabled(true);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);


    connect(ui->macEdit, &QLineEdit::textChanged,this, &WiFiLocator::onMacTextChanged);
    connect(ui->searchButton, &QPushButton::clicked,this, &WiFiLocator::onSearchClicked);
    connect(ui->tableModeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),this, &WiFiLocator::onTableModeChanged);
    connect(ui->filterEdit, &QLineEdit::textChanged, &_proxyModel, &QSortFilterProxyModel::setFilterFixedString);
    connect(ui->exportButton, &QPushButton::clicked,this, &WiFiLocator::onExportCsvClicked);
    if (_locatorClient) {
        connect(_locatorClient, &LocatorClient::requestStarted, this, [this]() {
            _isRequestSent = true;
            ui->searchButton->setEnabled(false);
        });
        connect(_locatorClient, &LocatorClient::requestFinished , this, [this]() {
            _isRequestSent = false;
            onMacTextChanged();
        });
    }
    updateDbStatus(false);
}

WiFiLocator::~WiFiLocator()
{
    delete ui;
}

SuccessTableModel* WiFiLocator::successModel() {
    return &_successModel;
}

FailedTableModel* WiFiLocator::failedModel() {
    return &_failedModel;
}

void WiFiLocator::updateDbStatus(bool connected) {
    ui->statusbar->showMessage(connected ? "БД: подключено":"БД НЕ подключено");
}

void WiFiLocator::onMacTextChanged() {
    ui->searchButton->setEnabled(!_isRequestSent && ui->macEdit->hasAcceptableInput());
}

void WiFiLocator::onSearchClicked() {
    if (!_locatorClient || !ui->macEdit->hasAcceptableInput()) {
        return;
    }
    _locatorClient->requestLocation(ui->macEdit->text());
}

void WiFiLocator::onTableModeChanged(int index) {
    if (index == 0) {
        _proxyModel.setSourceModel(&_successModel);
        _proxyModel.setSortRole(Qt::UserRole);
    } else {
        _proxyModel.setSourceModel(&_failedModel);
        _proxyModel.setSortRole(Qt::DisplayRole);
    }
}

void WiFiLocator::onExportCsvClicked() {
    QString filePath = QFileDialog::getSaveFileName(this,"Сохранить таблицу в CSV", "","CSV файлы (*.csv)");

    if (filePath.isEmpty()) {
        return;
    }
    if (!filePath.endsWith(".csv", Qt::CaseInsensitive)) {
        filePath += ".csv";
    }

    QString errorMsg;
    if (!CsvExporter::exportCsv(&_proxyModel, filePath, &errorMsg)) {
        QMessageBox::warning(this, "Ошибка экспорта", errorMsg);
    }
}

