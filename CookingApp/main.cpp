/**
 * @file main.cpp
 * @brief Entry point for the Culinary Science application.
 *
 * @author Garnet Jensen
 * @version 04.14.2026
 */

#include "mainwindow.h"

#include <QApplication>
#include <QFont>
#include <QFontDatabase>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QFontDatabase::addApplicationFont(":/fonts/Montserrat-Regular.ttf");
    QFontDatabase::addApplicationFont(":/fonts/Montserrat-Bold.ttf");
    QFont appFont("Montserrat", 10);
    appFont.setStyleStrategy(QFont::PreferAntialias);
    a.setFont(appFont);
    MainWindow w;
    w.show();
    return a.exec();
}
