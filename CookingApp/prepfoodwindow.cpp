#include "prepfoodwindow.h"
#include "ui_prepfoodwindow.h"
#include "kitchenview.h"

#include <QPushButton>
#include <QSignalBlocker>
#include <QVBoxLayout>

prepFoodWindow::prepFoodWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::prepFoodWindow)
{
    ui->setupUi(this);
    setupKitchenView();
    setupConnections();
}

prepFoodWindow::~prepFoodWindow()
{
    delete ui;
}

void prepFoodWindow::setupKitchenView()
{
    m_kitchenView = new KitchenView(this);

    auto *layout = new QVBoxLayout(ui->sceneHost);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(m_kitchenView);
}

void prepFoodWindow::setupConnections()
{
    connect(ui->flourButton, &QPushButton::toggled, this, [this](bool checked) {
        if (checked) {
            QSignalBlocker block(ui->mixButton);
            ui->mixButton->setChecked(false);
            m_kitchenView->setCurrentTool(KitchenView::ToolType::Flour);
        } else if (!ui->mixButton->isChecked()) {
            m_kitchenView->setCurrentTool(KitchenView::ToolType::None);
        }
    });

    connect(ui->mixButton, &QPushButton::toggled, this, [this](bool checked) {
        if (checked) {
            QSignalBlocker block(ui->flourButton);
            ui->flourButton->setChecked(false);
            m_kitchenView->setCurrentTool(KitchenView::ToolType::Mix);
        } else if (!ui->flourButton->isChecked()) {
            m_kitchenView->setCurrentTool(KitchenView::ToolType::None);
        }
    });
}
