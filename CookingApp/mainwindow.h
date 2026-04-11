/**
 * @file mainwindow.h
 * @brief Declares the main application window.
 *
 * Defines the main UI window class and its primary setup entry points.
 */
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class prepFoodWindow;

/**
 * @class MainWindow
 * @brief Main application window for launching UI flows.
 *
 * Owns the primary UI widgets and connects top-level actions.
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief Constructs the main window.
     *
     * @param parent Optional parent widget.
     */
    MainWindow(QWidget *parent = nullptr);

    /**
     * @brief Destroys the main window and UI resources.
     */
    ~MainWindow();

private:
    /**
     * @brief Wires UI signals to their corresponding slots.
     */
    void setupConnections();

private:
    /// Pointer to the generated UI object for this window.
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H
