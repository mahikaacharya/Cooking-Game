/**
 * @file prepfoodwindow.h
 * @brief Declares the preparation workflow dialog window.
 *
 * Defines the dialog used for ingredient selection and kitchen interaction.
 */
#ifndef PREPFOODWINDOW_H
#define PREPFOODWINDOW_H

#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui {
class prepFoodWindow;
}
QT_END_NAMESPACE

class KitchenView;

/**
 * @class prepFoodWindow
 * @brief Dialog for preparing ingredients and interacting with the kitchen.
 *
 * Manages the kitchen view and ingredient tool controls.
 */
class prepFoodWindow : public QDialog
{
    Q_OBJECT

public:
    /**
     * @brief Constructs the preparation dialog.
     *
     * @param parent Optional parent widget.
     */
    explicit prepFoodWindow(QWidget *parent = nullptr);

    /**
     * @brief Destroys the preparation dialog and UI resources.
     */
    ~prepFoodWindow();

private:
    /**
     * @brief Creates the kitchen view and embeds it in the dialog.
     */
    void setupKitchenView();

    /**
     * @brief Configures the ingredient tool buttons.
     */
    void setupToolButtons();

    /**
     * @brief Synchronizes button cursors with the active tool cursor.
     */
    void syncToolButtonCursors();

    /**
     * @brief Connects UI controls to kitchen actions.
     */
    void setupConnections();

    /// Pointer to the generated UI object for this dialog.
    Ui::prepFoodWindow *ui;

    /// Interactive kitchen view hosted within the dialog.
    KitchenView *kitchenView = nullptr;
};

#endif // PREPFOODWINDOW_H
