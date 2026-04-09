#include "prepfoodwindow.h"
#include "ui_prepfoodwindow.h"

prepFoodWindow::prepFoodWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::prepFoodWindow)
{
    ui->setupUi(this);
}

prepFoodWindow::~prepFoodWindow()
{
    delete ui;
}
