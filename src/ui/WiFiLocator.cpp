#include "ui/WiFiLocator.h"
#include "./ui_WiFiLocator.h"

#include <QVBoxLayout>
#include <QPushButton>

#include <QDebug>
#include <QLineEdit>
#include <QSqlDatabase>

WiFiLocator::WiFiLocator(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::WiFiLocator)
{
    ui->setupUi(this);
    QVBoxLayout *l = new QVBoxLayout(this);


    // QPushButton *button = new QPushButton("Click Me", this);
    // l->addWidget(button);

    // QLineEdit *lineEdit =
    // QLineEdit *lineEdit = new QLineEdit(this);
    // lineEdit->setInputMask(":::::");
    // l->addWidget(lineEdit);
    setLayout(l);
    // connect(button, &QPushButton::clicked, this, &WiFiLocator::clicked);

}

WiFiLocator::~WiFiLocator()
{
    delete ui;
}

void WiFiLocator::clicked()
{
    qDebug() << "Click";
}
