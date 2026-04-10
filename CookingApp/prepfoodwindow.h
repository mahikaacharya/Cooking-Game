#ifndef PREPFOODWINDOW_H
#define PREPFOODWINDOW_H

#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui {
class prepFoodWindow;
}
QT_END_NAMESPACE

class KitchenView;

class prepFoodWindow : public QDialog
{
    Q_OBJECT

public:
    explicit prepFoodWindow(QWidget *parent = nullptr);
    ~prepFoodWindow();

private:
    void setupKitchenView();
    void setupConnections();

    Ui::prepFoodWindow *ui;
    KitchenView *m_kitchenView = nullptr;
};

#endif // PREPFOODWINDOW_H
