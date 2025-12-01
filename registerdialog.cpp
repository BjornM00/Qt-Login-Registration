#include "registerdialog.h"
#include "ui_registerdialog.h"
#include <QMessageBox>

RegisterDialog::RegisterDialog(QWidget *parent)
    : QDialog(parent)
{
    ui = new Ui::RegisterDialog;   // create the UI object
    ui->setupUi(this); // load the .ui file

    usernames = nullptr; // will be set by MainWindow
    passwords = nullptr;
}

RegisterDialog::~RegisterDialog()
{
    delete ui;
}

void RegisterDialog::setUserDatabase(std::vector<QString>* un,
                                     std::vector<QString>* pw)
{
    usernames = un;
    passwords = pw;
}

void RegisterDialog::on_btnSubmit_clicked()
{
    // make sure we have the real database
    if (usernames == nullptr || passwords == nullptr) {
        QMessageBox::critical(this, "Error", "User database missing!");
        return;
    }


    QString username = ui->leUsername->text().trimmed();
    QString password = ui->lePassword->text();
    QString confirm  = ui->leConfirm->text();


    if (username.isEmpty() || password.isEmpty() || confirm.isEmpty()) {
        QMessageBox::warning(this, "Error", "All fields are required.");
        return;
    }


    if (password != confirm) {
        QMessageBox::warning(this, "Error", "Passwords do not match.");
        return;
    }

    // check if username already exists
    for (int i = 0; i < usernames->size(); i++) {
        if ((*usernames)[i] == username) {
            QMessageBox::warning(this, "Error", "Username already exists.");
            return;
        }
    }

    // add new account
    usernames->push_back(username);
    passwords->push_back(password);

    QMessageBox::information(this, "Success", "Registration complete!");
    accept();
}
