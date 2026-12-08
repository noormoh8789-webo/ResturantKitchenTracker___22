#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    void chooseAction(QPushButton *button, const QList<QPair<QString, int>> &actions);
    void runAction(int choice, const QString &title);
    void refreshCounts();

    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
