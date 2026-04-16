#include "prepfoodwindow.h"
#include "ui_prepfoodwindow.h"
#include "kitchenview.h"

#include <QIcon>
#include <QPushButton>
#include <QSignalBlocker>
#include <QSize>
#include <QVector>
#include <QPair>
#include <QVBoxLayout>

prepFoodWindow::prepFoodWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::prepFoodWindow)
{
    ui->setupUi(this);
    setupKitchenView();
    setupToolButtons();
    syncToolButtonCursors();
    setupConnections();
}

prepFoodWindow::~prepFoodWindow()
{
    delete ui;
}

void prepFoodWindow::setupKitchenView()
{
    kitchenView = new KitchenView(this);

    auto *layout = new QVBoxLayout(ui->sceneHost);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(kitchenView);
}

void prepFoodWindow::setupToolButtons()
{
    const QSize buttonSize(90, 90);
    const QString baseStyle =
        "QPushButton { border: none; background: transparent; }";

    auto applyImageButton = [buttonSize, baseStyle](QPushButton *button, const QString &path) {
        button->setFixedSize(buttonSize);
        button->setText("");
        button->setFlat(true);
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
}

void prepFoodWindow::syncToolButtonCursors()
{
    const QCursor cursor = kitchenView->cursor();
    ui->flourButton->setCursor(cursor);
    ui->yeastButton->setCursor(cursor);
    ui->butterButton->setCursor(cursor);
    ui->sugarButton->setCursor(cursor);
    ui->saltButton->setCursor(cursor);
    ui->waterButton->setCursor(cursor);
    ui->mixButton->setCursor(cursor);
}

void prepFoodWindow::setupConnections()
{
    ui->ingredients->setExclusive(false);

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
