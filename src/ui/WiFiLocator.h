#ifndef WIFILOCATOR_H
#define WIFILOCATOR_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class WiFiLocator;
}
QT_END_NAMESPACE

class WiFiLocator : public QMainWindow
{
    Q_OBJECT

public:
    explicit WiFiLocator(QWidget *parent = nullptr);
    ~WiFiLocator() override;

private:
    Ui::WiFiLocator *ui;

public slots:
    void clicked();
};

#endif // WIFILOCATOR_H
