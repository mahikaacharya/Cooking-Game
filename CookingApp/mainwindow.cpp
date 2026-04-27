/**
 * @file mainwindow.cpp
 * @brief Implementation of the main application window and UI controller.
 *
 * @author Garnet Jensen, Mahika Acharya, Tuyet Minh Vu and Fernando Lemus
 * @version 04.26.2026
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "KitchenView.h"
#include "RecipeManager.h"
#include "Recipe.h"

#include <QMediaPlayer>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QResizeEvent>
#include <QtGlobal>
#include <QUrl>
#include <QVBoxLayout>
#include <stdexcept>
#include <QAudioOutput>

using std::invalid_argument;

namespace {
constexpr auto fontStyle = "Montserrat";

// Helper to create standardized application fonts
QFont makeAppFont(int pointSize, QFont::Weight weight)
{
    QFont font(fontStyle, pointSize);
    font.setWeight(weight);
    font.setStyleStrategy(QFont::PreferAntialias);
    return font;
}

// Generates font used for title headers
QFont makeBubblyTitleFont(int pointSize = 46)
{
    return makeAppFont(pointSize, QFont::DemiBold);
}

// Generates font for main menu
QFont makeMenuFont(int pointSize)
{
    return makeAppFont(pointSize, QFont::DemiBold);
}

// Generates font for body text
QFont makeBodyFont(int pointSize)
{
    return makeAppFont(pointSize, QFont::Normal);
}

// Renders outlined title image for headers
QPixmap buildOutlinedTitle(const QString &title)
{
    const QFont titleFont = makeBubblyTitleFont();
    QPainterPath textPath;
    textPath.addText(0, 0, titleFont, title);

    const QRectF textBounds = textPath.boundingRect();
    const qreal outlineWidth = 8.0;
    const int padding = static_cast<int>(outlineWidth * 2);
    const QSize pixmapSize(
        static_cast<int>(textBounds.width()) + padding * 2,
        static_cast<int>(textBounds.height()) + padding * 2
        );

    QPixmap titlePixmap(pixmapSize);
    titlePixmap.fill(Qt::transparent);

    QPainter painter(&titlePixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::TextAntialiasing, true);
    painter.translate(
        padding - textBounds.left(),
        padding - textBounds.top()
        );

    painter.fillPath(textPath.translated(3.0, 4.0), QColor(60, 37, 22, 110));

    QPen outlinePen(QColor(0x7A, 0x49, 0x21), outlineWidth, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    painter.strokePath(textPath, outlinePen);
    painter.fillPath(textPath, QColor(0xDE, 0x90, 0x2B));

    return titlePixmap;
}}

// Constructs MainWindow
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setupMainMenu();
    setupTutorialPage();
    setupSimulationPage();
    setupFinalPage();
    setupKitchenView();
    setupToolButtons();
    setupBackgroundMusic();
    setupMusicToggleButton();
    syncToolButtonCursors();
    setupConnections();
    positionOverlayControls();
}

// Destructor
MainWindow::~MainWindow()
{
    delete ui;
}

// Configures visuals and styles for selection menu
void MainWindow::setupMainMenu()
{
    ui->label->setText("");
    ui->label->setPixmap(buildOutlinedTitle("Mama's Cooking Lessons"));
    ui->label->setAlignment(Qt::AlignCenter);

    ui->instructionsLabel->setFont(makeMenuFont(16));
    ui->instructionsLabel->setWordWrap(true);
    ui->instructionsLabel->setAlignment(Qt::AlignCenter);

    const auto applyMenuCardStyle = [](QFrame *cardFrame,
                                       QLabel *pictureLabel,
                                       QLabel *titleLabel,
                                       QLabel *descriptionLabel,
                                       const QString &titleText,
                                       const QString &imagePath) {
        cardFrame->setMinimumHeight(108);
        pictureLabel->setFixedSize(138, 86);
        pictureLabel->setAlignment(Qt::AlignCenter);

        titleLabel->setText(titleText);
        titleLabel->setTextFormat(Qt::PlainText);
        titleLabel->setFont(makeMenuFont(22));
        titleLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);

        descriptionLabel->setFont(makeBodyFont(15));
        descriptionLabel->setWordWrap(true);
        QPixmap pix(imagePath);
        pix = pix.scaled(
            pictureLabel->size() - QSize(20, 16),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
            );
        pictureLabel->setPixmap(pix);
    };

    applyMenuCardStyle(ui->breadButton, ui->breadPicture, ui->breadTitle, ui->breadDescription, "Bread", ":/bread.jpg");
    applyMenuCardStyle(ui->cookieButton, ui->cookiePicture, ui->cookieTitle, ui->cookieDescription, "Sugar Cookies", ":/cookie.jpg");
    applyMenuCardStyle(ui->caramelButton, ui->caramelPicture, ui->caramelTitle, ui->caramelDescription, "Caramel Sauce", ":/caramel.jpg");
    applyMenuCardStyle(ui->vinaigretteButton, ui->vinaigrettePicture, ui->vinaigretteTitle, ui->vinaigretteDescription, "Classic Vinaigrette", ":/vinaigrette.jpg");
    applyMenuCardStyle(ui->cheesecakeButton, ui->cheesecakePicture, ui->cheesecakeTitle, ui->cheesecakeDescription, "Classic Cheesecake", ":/cheesecake.jpg");
}

// Initializes buttons and typography for tutorial page
void MainWindow::setupTutorialPage()
{
    ui->recipeTitle->setText("");
    ui->recipeTitle->setAlignment(Qt::AlignCenter);

    ui->explanationLabel->setFont(makeBodyFont(16));
    ui->explanationLabel->setWordWrap(true);
    ui->explanationLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    ui->exampleRecipeLabel->setFont(makeBodyFont(16));
    ui->exampleRecipeLabel->setWordWrap(true);
    ui->exampleRecipeLabel->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    ui->returnMainMenuScience->setFont(makeMenuFont(16));
    ui->simulateButton->setFont(makeMenuFont(16));
    ui->returnMainMenuScience->setMinimumHeight(68);
    ui->simulateButton->setMinimumHeight(68);
}

// Sets up simulation layout and button styles
void MainWindow::setupSimulationPage()
{
    ui->recipeTitle_2->setText("");
    ui->recipeTitle_2->setAlignment(Qt::AlignCenter);

    ui->recomendedRecipe->setFont(makeBodyFont(15));
    ui->recomendedRecipe->setWordWrap(true);
    ui->recomendedRecipe->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    ui->userRecipe->setFont(makeBodyFont(15));
    ui->userRecipe->setWordWrap(true);
    ui->userRecipe->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    ui->submitButton->setFont(makeMenuFont(16));
    ui->submitButton->setMinimumHeight(68);
    ui->heatButton->setFont(makeMenuFont(13));
    ui->heatButton->setFixedSize(78, 54);
}

// Configures layout for final results
void MainWindow::setupFinalPage()
{
    ui->recipeTitle_3->setText("");
    ui->recipeTitle_3->setAlignment(Qt::AlignCenter);

    ui->userRecipe_2->setFont(makeBodyFont(15));
    ui->userRecipe_2->setWordWrap(true);
    ui->userRecipe_2->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    ui->outcome->setFont(makeBodyFont(15));
    ui->outcome->setWordWrap(true);
    ui->outcome->setAlignment(Qt::AlignLeft | Qt::AlignTop);

    ui->returnMainMenu->setFont(makeMenuFont(16));
    ui->repeatRecipeButton->setFont(makeMenuFont(16));
    ui->returnMainMenu->setMinimumHeight(68);
    ui->repeatRecipeButton->setMinimumHeight(68);
}

// Embeds kitchen view into main UI
void MainWindow::setupKitchenView()
{
    kitchenView = new KitchenView(this);

    auto *layout = new QVBoxLayout(ui->sceneHost);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(kitchenView);
}

// Initializes and starts background audio
void MainWindow::setupBackgroundMusic()
{
    m_musicPlayer = new QMediaPlayer(this);
    m_musicAudioOutput = new QAudioOutput(this);
    m_musicAudioOutput->setVolume(0.35f);
    m_musicPlayer->setAudioOutput(m_musicAudioOutput);
    m_musicPlayer->setSource(QUrl("qrc:/bgmusic.mp3"));

    connect(m_musicPlayer,
            &QMediaPlayer::mediaStatusChanged,
            this,
            [this](QMediaPlayer::MediaStatus status) {
                if (status == QMediaPlayer::EndOfMedia && m_musicEnabled) {
                    m_musicPlayer->setPosition(0);
                    m_musicPlayer->play();
                }
            });

    if (m_musicEnabled) {
        m_musicPlayer->play();
    }
}

// Music toggle overlay button
void MainWindow::setupMusicToggleButton()
{
    m_musicToggleButton = new QPushButton(ui->centralwidget);
    m_musicToggleButton->setCheckable(true);
    m_musicToggleButton->setChecked(m_musicEnabled);
    m_musicToggleButton->setFont(makeMenuFont(13));
    m_musicToggleButton->setCursor(Qt::PointingHandCursor);
    m_musicToggleButton->setFixedSize(118, 42);
    m_musicToggleButton->setStyleSheet(
        "QPushButton {"
        "background-color: rgba(34, 34, 34, 170);"
        "color: #FCF5E8;"
        "border: 2px solid rgba(252, 245, 232, 210);"
        "border-radius: 16px;"
        "padding: 6px 12px;"
        "}"
        "QPushButton:hover {"
        "background-color: rgba(52, 52, 52, 190);"
        "}"
        "QPushButton:checked {"
        "background-color: rgba(222, 144, 43, 205);"
        "border-color: #DDAA3D;"
        "}"
    );
    updateMusicToggleButton();
    m_musicToggleButton->raise();

    connect(m_musicToggleButton,
            &QPushButton::toggled,
            this,
            [this](bool checked) {
                m_musicEnabled = checked;
                updateMusicToggleButton();

                if (!m_musicPlayer) {
                    return;
                }

                if (m_musicEnabled) {
                    m_musicPlayer->setPosition(0);
                    m_musicPlayer->play();
                } else {
                    m_musicPlayer->stop();
                }
            });
}

// Synchronizes button text with audio state
void MainWindow::updateMusicToggleButton()
{
    if (!m_musicToggleButton) {
        return;
    }

    m_musicToggleButton->setText(m_musicEnabled ? "Music: On" : "Music: Off");
}

// Keeps music control in top right
void MainWindow::positionOverlayControls()
{
    if (!m_musicToggleButton || !ui->centralwidget) {
        return;
    }

    const int margin = 18;
    const QSize buttonSize = m_musicToggleButton->size();
    m_musicToggleButton->move(
        ui->centralwidget->width() - buttonSize.width() - margin,
        margin
        );
    m_musicToggleButton->raise();
}

// Custom styling to ingredient tool buttons
void MainWindow::setupToolButtons()
{
    const QSize buttonSize(90, 90);
    const QString baseStyle =
        "QPushButton { border: none; background: transparent; }";

    auto applyImageButton = [buttonSize, baseStyle](QPushButton *button, const QString &path) {
        button->setFixedSize(buttonSize);
        button->setText("");
        button->setFlat(true);
        button->setCheckable(true);
        button->setStyleSheet(baseStyle + QString(" QPushButton { border-image: url(%1) 0 0 0 0 stretch stretch; }")
                                              .arg(path));
    };

    applyImageButton(ui->flourButton, ":/flour.png");
    applyImageButton(ui->yeastButton, ":/yeast.png");
    applyImageButton(ui->butterButton, ":/butter.png");
    applyImageButton(ui->creamButton, ":/cream.png");
    applyImageButton(ui->creamcheeseButton, ":/creamcheese.png");
    applyImageButton(ui->eggButton, ":/eggs.png");
    applyImageButton(ui->sugarButton, ":/sugar.png");
    applyImageButton(ui->mustardButton, ":/mustard.png");
    applyImageButton(ui->oilButton, ":/oil.png");
    applyImageButton(ui->saltButton, ":/salt.png");
    applyImageButton(ui->vanillaButton, ":/vanilla.png");
    applyImageButton(ui->waterButton, ":/water.png");
    applyImageButton(ui->vinegarButton, ":/vinegar.png");
    applyImageButton(ui->mixButton, ":/whisk.png");

    ui->recomendedRecipe->setCursor(kitchenView->cursor());
    ui->userRecipe->setCursor(kitchenView->cursor());
}

// Specialist lab cursor
void MainWindow::syncToolButtonCursors()
{
    const QCursor cursor = kitchenView->cursor();
    ui->simulationPage->setCursor(cursor);
    ui->flourButton->setCursor(cursor);
    ui->yeastButton->setCursor(cursor);
    ui->butterButton->setCursor(cursor);
    ui->creamButton->setCursor(cursor);
    ui->creamcheeseButton->setCursor(cursor);
    ui->eggButton->setCursor(cursor);
    ui->sugarButton->setCursor(cursor);
    ui->mustardButton->setCursor(cursor);
    ui->oilButton->setCursor(cursor);
    ui->saltButton->setCursor(cursor);
    ui->vanillaButton->setCursor(cursor);
    ui->waterButton->setCursor(cursor);
    ui->vinegarButton->setCursor(cursor);
    ui->mixButton->setCursor(cursor);
    ui->recomendedRecipe->setCursor(cursor);
    ui->userRecipe->setCursor(cursor);

    ui->thermometer->setRange(70, 360);
    ui->thermometer->setValue(70);
    ui->thermometer->setTickPosition(QSlider::TicksBothSides);
    ui->thermometer->setTickInterval(10);
    ui->thermometer->setVisible(false);
    ui->thermometer->setStyleSheet(R"(
        QSlider::groove:vertical {
            background: #e0e0e0;
            width: 10px;
            border-radius: 5px;
        }

        QSlider::add-page:vertical {
            background: qlineargradient(x1:0, y1:1, x2:0, y2:0,
                                        stop:0 #4444ff, stop:1 #ff0000);
            border-radius: 5px;
        }

        QSlider::handle:vertical {
            background: red;
            border: 2px solid darkred;
            height: 20px;
            width: 20px;
            margin: -5px;
            border-radius: 10px;
        }
    )");
    }

// Maps UI signals to slots
void MainWindow::setupConnections()
{
    //Enable to check or recheck the button
    ui->ingredients->setExclusive(false);

    ui->breadButton->installEventFilter(this);
    ui->cookieButton->installEventFilter(this);
    ui->caramelButton->installEventFilter(this);
    ui->vinaigretteButton->installEventFilter(this);
    ui->cheesecakeButton->installEventFilter(this);

    connect(ui->heatButton,
            &QPushButton::clicked,
            this,
            [this]() {
                bool isOn = ui->thermometer->isVisible();
                ui->thermometer->setVisible(!isOn);
                ui->thermometer->raise();
            });

    connect(ui->returnMainMenuScience,
            &QPushButton::clicked,
            this,
            [this]() {
                ui->stackedWidget->setCurrentWidget(ui->mainMenu);
                recipe = "";
            });

    connect(ui->returnMainMenu,
            &QPushButton::clicked,
            this,
            [this]() {
                ui->stackedWidget->setCurrentWidget(ui->mainMenu);
                recipe = "";
                kitchenView->resetWeights();
            });


    connect(ui->repeatRecipeButton,
            &QPushButton::clicked,
            this,
            [this]() {
                kitchenView->clearSimulation();
                ui->scaleLabel->setText("0g");
                ui->thermometer->setValue(0);
                ui->thermometer->setVisible(false);
                m_latestBowlWeights.clear();

                // Reset buttons
                for (auto btn : ui->ingredients->buttons()) {
                    QSignalBlocker block(btn);
                    btn->setChecked(false);
                }
                syncToolButtonCursors();

                if (!m_currentRecipe) return;

                fillSimulationPage(
                    m_currentRecipe->getName(),
                    m_currentRecipe->getExampleRecipe(),
                    m_currentRecipe->getIncludedIngredients()
                    );
            });

    connect(this,
            &MainWindow::recipeSelected,
            this,
            [this](QString name) {
                m_currentRecipe = m_recipeManager.getRecipe(name);
                if (!m_currentRecipe) return;

                fillSciencePage(
                    m_currentRecipe->getName(),
                    m_currentRecipe->getScienceTopic(),
                    m_currentRecipe->getExampleRecipe()
                    );
            });

    connect(ui->simulateButton, 
            &QPushButton::clicked,
            this,
            [this]() {
                kitchenView->clearSimulation();
                ui->thermometer->setValue(0);
                ui->thermometer->setVisible(false);
                m_latestBowlWeights.clear();

                // Reset buttons
                for (auto btn : ui->ingredients->buttons()) {
                    QSignalBlocker block(btn);
                    btn->setChecked(false);
                }
                syncToolButtonCursors();

                if (!m_currentRecipe) return;

                fillSimulationPage(
                    m_currentRecipe->getName(),
                    m_currentRecipe->getExampleRecipe(),
                    m_currentRecipe->getIncludedIngredients()
                    );
            });

    connect(ui->submitButton, 
            &QPushButton::clicked,
            this,
            [this]() {
                if (!m_currentRecipe) return;

                // Final evaluation
                Recipe::EvaluationResult finalResult = m_currentRecipe->evaluate(m_latestBowlWeights);

                //user recipe card
                QString display = "Your Recipe:\n";
                for (auto it = m_latestBowlWeights.begin(); it != m_latestBowlWeights.end(); ++it) {
                    if (it.value() != 0) {
                        QString unit = "g";
                        if (it.key() == "Heat") unit = "°F";
                        display += it.key() + ": " + QString::number(it.value()) + unit + "\n";
                    }
                }

                // Populate the final UI page
                fillFinalResult(
                    m_currentRecipe->getName(),
                    display,
                    finalResult.outcome
                    );
            });


    connect(kitchenView,
            &KitchenView::bowlWeightsChanged,
            this,
            [this](QMap<QString, float> weights) {
                float temp = m_latestBowlWeights["Heat"];
                m_latestBowlWeights = weights; // Keep a local copy for whenever Submit is clicked
                m_latestBowlWeights["Heat"] = temp;

                //user recipe card
                QString display = "Your Recipe:\n";
                for (auto it = m_latestBowlWeights.begin(); it != m_latestBowlWeights.end(); ++it) {
                    if (it.value() != 0) {
                        QString unit = "g";
                        if (it.key() == "Heat") unit = "°F";
                        display += it.key() + ": " + QString::number(it.value()) + unit + "\n";
                    }
                }
                ui->userRecipe->setText(display);
            });

    connect(kitchenView, &KitchenView::totalGramsChanged,
            this, [this](float totalGrams) {
                ui->scaleLabel->setText(QString("%1g").arg(
                    static_cast<int>(totalGrams)
                    ));
            });

    connect(ui->thermometer,
            &QAbstractSlider::valueChanged,
            this,
            [this](int temp) {
                m_latestBowlWeights["Heat"] = temp;

                //user recipe card
                QString display = "Your Recipe:\n";
                for (auto it = m_latestBowlWeights.begin(); it != m_latestBowlWeights.end(); ++it) {
                    if (it.value() != 0) {
                        QString unit = "g";
                        if (it.key() == "Heat") unit = "°F";
                        display += it.key() + ": " + QString::number(it.value()) + unit + "\n";
                    }
                }
                ui->userRecipe->setText(display);
            });

    const QVector<QPair<QPushButton *, KitchenView::ToolType>> toolButtons = {
        {ui->flourButton, KitchenView::ToolType::Flour},
        {ui->yeastButton, KitchenView::ToolType::Yeast},
        {ui->butterButton, KitchenView::ToolType::Butter},
        {ui->creamButton, KitchenView::ToolType::Cream},
        {ui->creamcheeseButton, KitchenView::ToolType::CreamCheese},
        {ui->eggButton, KitchenView::ToolType::Egg},
        {ui->sugarButton, KitchenView::ToolType::Sugar},
        {ui->mustardButton, KitchenView::ToolType::Mustard},
        {ui->oilButton, KitchenView::ToolType::Oil},
        {ui->saltButton, KitchenView::ToolType::Salt},
        {ui->vanillaButton, KitchenView::ToolType::Vanilla},
        {ui->waterButton, KitchenView::ToolType::Water},
        {ui->vinegarButton, KitchenView::ToolType::Vinegar},
        {ui->mixButton, KitchenView::ToolType::Whisk}
    };

    QVector<QPushButton *> buttons;
    buttons.reserve(toolButtons.size());
    for (const auto &entry : toolButtons) {
        buttons.append(entry.first);
    }

    for (const auto &entry : toolButtons) {
        QPushButton *button = entry.first;
        const KitchenView::ToolType tool = entry.second;

        connect(button, &QPushButton::toggled, this, [this, buttons, button, tool](bool checked) {
            if (checked) {
                for (QPushButton *other : buttons) {
                    if (other == button) {
                        continue;
                    }
                    QSignalBlocker block(other);
                    other->setChecked(false);
                }
                kitchenView->setCurrentTool(tool);
                syncToolButtonCursors();
            } else {
                bool anyChecked = false;
                for (QPushButton *other : buttons) {
                    if (other->isChecked()) {
                        anyChecked = true;
                        break;
                    }
                }
                if (!anyChecked) {
                    kitchenView->setCurrentTool(KitchenView::ToolType::None);
                    syncToolButtonCursors();
                }
            }
        });
    }
}

// Identifies which recipe card was clicked
bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress) {
        if (watched == ui->breadButton) {
            recipe = "Bread";
            emit recipeSelected(recipe);
        } else if (watched == ui->cookieButton) {
            recipe = "Sugar Cookies";
            emit recipeSelected(recipe);
        } else if (watched == ui->caramelButton) {
            recipe = "Caramel";
            emit recipeSelected(recipe);
        } else if (watched == ui->vinaigretteButton) {
            recipe = "Vinaigrette";
            emit recipeSelected(recipe);
        } else if (watched == ui->cheesecakeButton) {
            recipe = "Cheesecake";
            emit recipeSelected(recipe);
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

// Window size changes
void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    positionOverlayControls();
}

// Content for scientific background info page
void MainWindow::fillSciencePage(QString recipeTitle, QString recipeScience, QString exampleRecipe)
{
    ui->stackedWidget->setCurrentWidget(ui->tutorialPage);
    ui->recipeTitle->setPixmap(buildOutlinedTitle(recipeTitle));
    ui->explanationLabel->setText(recipeScience);
    ui->exampleRecipeLabel->setText(exampleRecipe);
}

// Preps interface with correct recipe tools
void MainWindow::fillSimulationPage(QString recipeTitle, QString recipePercentages, vector<bool> includedIngredients)
{
    ui->stackedWidget->setCurrentWidget(ui->simulationPage);
    ui->recipeTitle_2->setPixmap(buildOutlinedTitle(recipeTitle));
    ui->recomendedRecipe->setText(recipePercentages);

    if ((int)(includedIngredients.size()) != 15) {
        throw new invalid_argument("includedIngredients bool array does match total number of ingredient buttons");
    }
    int i = 0;
    for (auto btn : ui->ingredients->buttons()) {
        btn->setVisible(includedIngredients[i]);
        btn->raise();
        i++;
    }
}

// Displays feedback and users results on summary page
void MainWindow::fillFinalResult(QString recipeTitle, QString userRecipe, QString results)
{
    ui->stackedWidget->setCurrentWidget(ui->finalPage);
    ui->recipeTitle_3->setPixmap(buildOutlinedTitle(recipeTitle));

    ui->userRecipe_2->setTextFormat(Qt::RichText);
    QString normalizedRecipe = userRecipe;
    normalizedRecipe.replace("\r\n", "\n");

    const QStringList lines = normalizedRecipe.split("\n");
    const QString firstLine = lines.value(0);
    const QString firstLineLower = firstLine.toLower();
    const bool hasHeaderLine = firstLineLower == "your recipe" || firstLineLower == "your recipe:";

    if (hasHeaderLine) {
        QStringList restLines = lines;
        if (!restLines.isEmpty()) {
            restLines.removeFirst();
        }
        while (!restLines.isEmpty() && restLines.first().isEmpty()) {
            restLines.removeFirst();
        }

        QString htmlRest = restLines.join("\n").toHtmlEscaped();
        htmlRest.replace("\n", "<br>");
        if (htmlRest.isEmpty()) {
            ui->userRecipe_2->setText(QString("<b>%1</b>").arg(firstLine.toHtmlEscaped()));
        } else {
            ui->userRecipe_2->setText(QString("<b>%1</b><br>%2")
                                         .arg(firstLine.toHtmlEscaped())
                                         .arg(htmlRest));
        }
    } else {
        QString html = normalizedRecipe.toHtmlEscaped();
        html.replace("\n", "<br>");
        ui->userRecipe_2->setText(html);
    }

    ui->outcome->setText(results);
}
