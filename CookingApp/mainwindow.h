/**
 * @file MainWindow.h
 * @brief Declares the main application window.
 * Defines the main UI window class and its primary setup entry points.
 *
 * @author Garnet Jensen
 * @version 04.21.2026
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <vector>
#include "KitchenView.h"
#include "RecipeManager.h"
#include "Recipe.h"

using std::vector;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QAudioOutput;
class QMediaPlayer;
class QPushButton;
class QResizeEvent;

/**
 * @brief The primary UI widgets and connects top-level actions.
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
     * @brief Sets the pictures for the main menu buttons.
     */
    void setupMainMenu();

    /**
     * @brief Applies the tutorial page visual styling.
     */
    void setupTutorialPage();

    /**
     * @brief Applies the simulation page visual styling.
     */
    void setupSimulationPage();

    /**
     * @brief Applies the final result page visual styling.
     */
    void setupFinalPage();

    /**
     * @brief Sets up looping background music playback.
     */
    void setupBackgroundMusic();

    /**
     * @brief Creates and styles the music toggle button.
     */
    void setupMusicToggleButton();

    /**
     * @brief Refreshes the music toggle button label.
     */
    void updateMusicToggleButton();

    /**
     * @brief Positions overlay controls relative to the current window size.
     */
    void positionOverlayControls();

    /**
     * @brief Allows the QFrames used for the recipes be clicked.
     *
     * @param watched The object being watched.
     * @param event The event being filtered.
     * @return bool representing if the event was handled.
     */
    bool eventFilter(QObject *watched, QEvent *event) override;

    /**
     * @brief Handles window resize events to reposition UI elements.
     *
     * @param event The resize event data.
     */
    void resizeEvent(QResizeEvent *event) override;

private:
    // Pointer to the generated UI object for this window.
    Ui::MainWindow *ui;

    // Interactive kitchen view hosted within the dialog.
    KitchenView *kitchenView = nullptr;

    // The name of the currently active recipe category.
    QString recipe;

    // Manager handling the lifecycle and data of all recipe experiments.
    RecipeManager m_recipeManager;

    // Pointer to the specific recipe currently being simulated.
    Recipe* m_currentRecipe = nullptr;

    // Storage for the real-time mass data provided by the physics engine.
    QMap<QString, float> m_latestBowlWeights;

    // Multimedia player used for background audio.
    QMediaPlayer *m_musicPlayer = nullptr;

    // Audio output interface for the music player.
    QAudioOutput *m_musicAudioOutput = nullptr;

    // UI button used to toggle background music.
    QPushButton *m_musicToggleButton = nullptr;

    // Flag representing the current state of the audio system.
    bool m_musicEnabled = true;

signals:
    /**
     * @brief Emitted when a user selects a recipe from the menu.
     * @param recipeName The name of the chosen recipe
     */
    void recipeSelected(const QString &recipeName);

    /**
     * @brief Emitted when the user transitions to the simulation stage.
     * @param recipeName The name of the active recipe
     */
    void simulationStarted(const QString &recipeName);

    /**
     * @brief Emitted when the user submits their final ingredient mix.
     * @param recipeName The name of the recipe being evaluated
     */
    void simulationSubmitted(const QString &recipeName);

    /**
     * @brief Emitted to request scientific background information for a recipe.
     * @param recipeName The name of the recipe to query
     */
    void recipeInfo(const QString &recipeName);

public slots:
    /**
     * @brief Populates the science information page.
     *
     * @param recipeTitle Title of the recipe.
     * @param recipeScience Scientific background text.
     * @param exampleRecipe Example measurements.
     */
    void fillSciencePage(QString recipeTitle, QString recipeScience, QString exampleRecipe);

    /**
     * @brief Populates the simulation interface.
     *
     * @param recipeTitle Title of the recipe.
     * @param recipePercentages Target ratios text.
     * @param includedIngredients Visibility mask for tools.
     */
    void fillSimulationPage(QString recipeTitle, QString recipePercentages, vector<bool> includedIngredients);

    /**
     * @brief Populates the final result display.
     *
     * @param recipeTitle Title of the recipe.
     * @param userRecipe The user's final measurements.
     * @param results The feedback results text.
     */
    void fillFinalResult(QString recipeTitle, QString userRecipe, QString results);
};

#endif // MAINWINDOW_H
