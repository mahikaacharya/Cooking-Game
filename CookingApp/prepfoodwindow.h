#ifndef PREPFOODWINDOW_H
#define PREPFOODWINDOW_H

#include <QDialog>

namespace Ui {
class prepFoodWindow;
}

class prepFoodWindow : public QDialog
{
    Q_OBJECT

public:
    explicit prepFoodWindow(QWidget *parent = nullptr);
    ~prepFoodWindow();

private:
    Ui::prepFoodWindow *ui;
};

#endif // PREPFOODWINDOW_H
