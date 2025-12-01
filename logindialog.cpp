#include "logindialog.h"
#include "ui_logindialog.h"
#include <QMessageBox>
#include <QLineEdit>

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LoginDialog)
{
    ui->setupUi(this);
    usernames = nullptr;
    passwords = nullptr;
}

LoginDialog::~LoginDialog()
{
    delete ui;
}

void LoginDialog::setUserDatabase(std::vector<QString>* un,
                                  std::vector<QString>* pw)
{
    usernames = un;
    passwords = pw;
}

void LoginDialog::on_cbShowPassword_toggled(bool checked)
{
    if (checked)
        ui->lePassword->setEchoMode(QLineEdit::Normal);
    else
        ui->lePassword->setEchoMode(QLineEdit::Password);
}


void LoginDialog::on_btnClearLogin_clicked()
{
    ui->leUsername->clear();
    ui->lePassword->clear();
    ui->lblStatus->clear();
    ui->leUsername->setFocus();
}

void LoginDialog::on_btnLoginConfirm_clicked()
{
    // make sure the database exists
    if (!usernames || !passwords) {
        QMessageBox::critical(this, "Error", "User database missing!");
        return;
    }


    QString username = ui->leUsername->text().trimmed(); // get username
    QString password = ui->lePassword->text(); // get password


    if (username.isEmpty()) {
        ui->lblStatus->setText("Enter a username.");
        ui->leUsername->setFocus();
        return;
    }

    if (password.isEmpty()) {
        ui->lblStatus->setText("Enter a password.");
        ui->lePassword->setFocus();
        return;
    }


    ui->lblStatus->clear();


    bool loginSuccessful = false;

    for (int i = 0; i < usernames->size(); i++) {
        if ((*usernames)[i] == username &&
            (*passwords)[i] == password) {

            loginSuccessful = true;
            break;
        }
    }


    if (loginSuccessful) {
        loginAttempts = 0; // reset attempts
        accept(); // close dialog with success
        return;
    }


    loginAttempts++; // if login failed

    ui->lblStatus->setText("Login failed.");
    QMessageBox::warning(this, "Login failed",
                         "Invalid username or password.");

    ui->lePassword->clear();
    ui->lePassword->setFocus();

    // lockout after 3 tries
    if (loginAttempts >= 3) {
        QMessageBox::critical(this, "Locked Out",
                              "Too many failed attempts.");
        reject(); // close dialog with failure
    }
}










