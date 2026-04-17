/**
 * @file mainwindow.h
 * @brief Declares the main application window.
 *
 * Defines the main UI window class and its primary setup entry points.
 */
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <vector>

#include "kitchenview.h"
#include "RecipeManager.h"
#include "Recipe.h"
#include "RecipeData.h"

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
     * @brief sets the pictures for the main menu buttons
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
     * @brief allows the QFrames used for the recipes be clicked
     * @param watched
     * @param event
     * @return
     */
    bool eventFilter(QObject *watched, QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    /// Pointer to the generated UI object for this window.
    Ui::MainWindow *ui;

    /// Interactive kitchen view hosted within the dialog.
    KitchenView *kitchenView = nullptr;

    QString recipe;

    RecipeManager m_recipeManager;       // Holds all 5 recipes
    Recipe* m_currentRecipe = nullptr;   // Tracks which recipe the user picked
    QMap<QString, float> m_latestBowlWeights; // Stores the data coming from Box2D
    QMediaPlayer *m_musicPlayer = nullptr;
    QAudioOutput *m_musicAudioOutput = nullptr;
    QPushButton *m_musicToggleButton = nullptr;
    bool m_musicEnabled = true;

signals:
    void recipeSelected(const QString &recipeName);
    void simulationStarted(const QString &recipeName);
    void simulationSubmitted(const QString &recipeName);
    void recipeInfo(const QString &recipeName);

public slots:
    void fillSciencePage(QString recipeTitle, QString recipeScience, QString exampleRecipe);
    void fillSimulationPage(QString recipeTitle, QString recipePercentages, vector<bool> includedIngredients);
    void fillFinalResult(QString recipeTitle, QString userRecipe, QString results);
};

#endif // MAINWINDOW_H
