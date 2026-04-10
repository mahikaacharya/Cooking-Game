#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "prepfoodwindow.h"

#include <QPushButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    prepFoodWindow dialog(this);
    dialog.exec();
}

MainWindow::~MainWindow()
{
    delete ui;
}
