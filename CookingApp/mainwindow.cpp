#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QPushButton>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setupMainMenu();
    setupKitchenView();
    setupToolButtons();
    syncToolButtonCursors();
    setupConnections();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupMainMenu()
{
    QPixmap pix(":/bread.jpg");
    pix = pix.scaled(ui->breadPicture->size(),
                     Qt::KeepAspectRatio,
                     Qt::SmoothTransformation);
    ui->breadPicture->setPixmap(pix);
    ui->breadPicture->setAlignment(Qt::AlignCenter);

    pix = QPixmap(":/cookie.jpg");
    pix = pix.scaled(ui->cookiePicture->size(),
                     Qt::KeepAspectRatio,
                     Qt::SmoothTransformation);
    ui->cookiePicture->setPixmap(pix);
    ui->cookiePicture->setAlignment(Qt::AlignCenter);

    pix = QPixmap(":/caramel.jpg");
    pix = pix.scaled(ui->caramelPicture->size(),
                     Qt::KeepAspectRatio,
                     Qt::SmoothTransformation);
    ui->caramelPicture->setPixmap(pix);
    ui->caramelPicture->setAlignment(Qt::AlignCenter);

    pix = QPixmap(":/vinegrette.jpg");
    pix = pix.scaled(ui->vinegrettePicture->size(),
                     Qt::KeepAspectRatio,
                     Qt::SmoothTransformation);
    ui->vinegrettePicture->setPixmap(pix);
    ui->vinegrettePicture->setAlignment(Qt::AlignCenter);

    pix = QPixmap(":/cheesecake.jpg");
    pix = pix.scaled(ui->cheesecakePicture->size(),
                     Qt::KeepAspectRatio,
                     Qt::SmoothTransformation);
    ui->cheesecakePicture->setPixmap(pix);
    ui->cheesecakePicture->setAlignment(Qt::AlignCenter);
}

void MainWindow::setupKitchenView()
{
    kitchenView = new KitchenView(this);

    auto *layout = new QVBoxLayout(ui->sceneHost);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(kitchenView);
}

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
    applyImageButton(ui->sugarButton, ":/sugar.png");
    applyImageButton(ui->saltButton, ":/salt.png");
    applyImageButton(ui->waterButton, ":/water.png");
    applyImageButton(ui->mixButton, ":/whisk.png");

    ui->recomendedRecipe->setCursor(kitchenView->cursor());
    ui->userRecipe->setCursor(kitchenView->cursor());
}

void MainWindow::syncToolButtonCursors()
{
    const QCursor cursor = kitchenView->cursor();
    ui->simulationPage->setCursor(cursor);
    ui->flourButton->setCursor(cursor);
    ui->yeastButton->setCursor(cursor);
    ui->butterButton->setCursor(cursor);
    ui->sugarButton->setCursor(cursor);
    ui->saltButton->setCursor(cursor);
    ui->waterButton->setCursor(cursor);
    ui->mixButton->setCursor(cursor);
    ui->recomendedRecipe->setCursor(cursor);
    ui->userRecipe->setCursor(cursor);
}

void MainWindow::setupConnections()
{
    ui->breadButton->installEventFilter(this);
    ui->cookieButton->installEventFilter(this);
    ui->caramelButton->installEventFilter(this);
    ui->vinegretteButton->installEventFilter(this);
    ui->cheesecakeButton->installEventFilter(this);

    connect(ui->returnScienceButton,
            &QPushButton::clicked,
            this,
            [this]() {
                ui->stackedWidget->setCurrentWidget(ui->mainMenu);
                recipe = "";
            });
    connect(ui->simulateButton,
            &QPushButton::clicked,
            this,
            [this]() {
                ui->stackedWidget->setCurrentWidget(ui->simulationPage);
                emit simulationStarted(recipe);
            });
    connect(ui->submitButton,
            &QPushButton::clicked,
            this,
            [this]() {
                ui->stackedWidget->setCurrentWidget(ui->finalPage);
                emit simulationSubmitted(recipe);
            });
    connect(ui->returnMainMenu,
            &QPushButton::clicked,
            this,
            [this]() {
                ui->stackedWidget->setCurrentWidget(ui->mainMenu);
                recipe = "";
            });
    connect(ui->repeatRecipeButton,
            &QPushButton::clicked,
            this,
            [this]() {
                ui->stackedWidget->setCurrentWidget(ui->simulationPage);
                emit simulationStarted(recipe);
            });

    const QVector<QPair<QPushButton *, KitchenView::ToolType>> toolButtons = {
        {ui->flourButton, KitchenView::ToolType::Flour},
        {ui->yeastButton, KitchenView::ToolType::Yeast},
        {ui->butterButton, KitchenView::ToolType::Butter},
        {ui->sugarButton, KitchenView::ToolType::Sugar},
        {ui->saltButton, KitchenView::ToolType::Salt},
        {ui->waterButton, KitchenView::ToolType::Water},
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

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress) {
        if (watched == ui->breadButton) {
            ui->stackedWidget->setCurrentWidget(ui->tutorialPage);
            recipe = "bread";
            emit recipeSelected(recipe);
        } else if (watched == ui->cookieButton) {
            ui->stackedWidget->setCurrentWidget(ui->tutorialPage);
            recipe = "cookie";
            emit recipeSelected(recipe);
        } else if (watched == ui->caramelButton) {
            ui->stackedWidget->setCurrentWidget(ui->tutorialPage);
            recipe = "caramel";
            emit recipeSelected(recipe);
        } else if (watched == ui->vinegretteButton) {
            ui->stackedWidget->setCurrentWidget(ui->tutorialPage);
            recipe = "vinegrette";
            emit recipeSelected(recipe);
        } else if (watched == ui->cheesecakeButton) {
            ui->stackedWidget->setCurrentWidget(ui->tutorialPage);
            recipe = "cheesecake";
            emit recipeSelected(recipe);
        }
    }
    return QMainWindow::eventFilter(watched, event);
}
