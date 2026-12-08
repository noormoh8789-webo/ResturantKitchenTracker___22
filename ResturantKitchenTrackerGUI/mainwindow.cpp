#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "kitchenbridge.h"

#include <QInputDialog>
#include <QMap>
#include <QMenu>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Sidebar
    connect(ui->Dashboard, &QPushButton::clicked, this, [this] { runAction(17, "Current Counts"); });
    connect(ui->pushButton, &QPushButton::clicked, this, [this] {
        chooseAction(ui->pushButton, {{"Add Menu Item", 1},
                                      {"Display Menu Items", 2},
                                      {"Search Menu Item", 3},
                                      {"Update Menu Item", 4},
                                      {"Delete Menu Item", 5}});
    });
    connect(ui->pushButton_2, &QPushButton::clicked, this, [this] { runAction(6, "Place New Order"); });
    connect(ui->pushButton_6, &QPushButton::clicked, this, [this] {
        chooseAction(ui->pushButton_6, {{"Display Waiting Orders", 7},
                                        {"Show Next Waiting Order", 8},
                                        {"Complete Next Order", 9},
                                        {"Cancel Waiting Order", 10}});
    });
    connect(ui->pushButton_3, &QPushButton::clicked, this, [this] {
        chooseAction(ui->pushButton_3, {{"Display Completed Orders", 11},
                                        {"Show Latest Completed Order", 12},
                                        {"Remove Latest Order from History", 13}});
    });
    connect(ui->pushButton_4, &QPushButton::clicked, this, [this] { runAction(14, "Search Ticket"); });
    connect(ui->pushButton_5, &QPushButton::clicked, this, [this] {
        chooseAction(ui->pushButton_5, {{"Display Tickets Inorder", 15},
                                        {"Display Tickets Preorder", 16}});
    });

    // Quick actions
    connect(ui->pushButton_7, &QPushButton::clicked, this, [this] { runAction(1, "Add Menu Item"); });
    connect(ui->pushButton_8, &QPushButton::clicked, this, [this] { runAction(6, "Place New Order"); });
    connect(ui->pushButton_9, &QPushButton::clicked, this, [this] { runAction(14, "Search Ticket"); });

    refreshCounts();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::chooseAction(QPushButton *button, const QList<QPair<QString, int>> &actions)
{
    QMenu menu(this);
    for (const auto &a : actions)
        menu.addAction(a.first)->setData(a.second);
    QAction *picked = menu.exec(button->mapToGlobal(QPoint(button->width(), 0)));
    if (picked)
        runAction(picked->data().toInt(), picked->text());
}

void MainWindow::runAction(int choice, const QString &title)
{
    // The values each terminal choice reads, in the same order it reads them
    static const QMap<int, QStringList> prompts = {
        {1, {"Enter Item ID:", "Enter Item Name:", "Enter Item Price:"}},
        {3, {"Enter Item ID:"}},
        {4, {"Enter Item ID:", "Enter the new item name:", "Enter the new price:"}},
        {5, {"Enter Item ID:"}},
        {6, {"Enter Ticket ID:", "Enter Menu Item ID:", "Enter Quantity:"}},
        {10, {"Enter Ticket ID to cancel:"}},
        {14, {"Enter Ticket ID:"}},
    };

    std::string input;
    for (const QString &prompt : prompts.value(choice)) {
        bool ok = false;
        QString value = QInputDialog::getText(this, title, prompt, QLineEdit::Normal, QString(), &ok);
        if (!ok)
            return; // user cancelled
        input += value.toStdString() + "\n";
    }

    QString output = QString::fromStdString(runChoice(choice, input)).trimmed();
    refreshCounts();

    QMessageBox box(this);
    box.setWindowTitle(title);
    box.setText(output);
    box.setStyleSheet("QLabel { font-family: Consolas, monospace; }");
    box.exec();
}

void MainWindow::refreshCounts()
{
    ui->lblMenuCount->setText(QString::number(menuCount()));
    ui->label_4->setText(QString::number(waitingCount()));
    ui->label_6->setText(QString::number(completedCount()));
    ui->lblBSTTickets->setText(QString::number(bstCount()));
}
