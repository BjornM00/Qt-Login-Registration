#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "logindialog.h"
#include "registerdialog.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->lblWelcome->setText("Welcome!");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnLogin_clicked()
{
    LoginDialog loginWindow; // make the login window
    loginWindow.setUserDatabase(&usernames, &passwords); // give it the data

    // this opens login dialog and waits until user finishes
    int result = loginWindow.exec();

    if (result == QDialog::Accepted)
        ui->lblWelcome->setText("Welcome!\nLogin successful");
    else
        ui->lblWelcome->setText("Login cancelled or failed.");
}

void MainWindow::on_btnRegister_clicked()
{
    RegisterDialog registerWindow; // open the register window
    registerWindow.setUserDatabase(&usernames, &passwords);
    registerWindow.exec(); // wait until user finishes
}



