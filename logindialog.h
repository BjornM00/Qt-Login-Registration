#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>
#include <vector>

namespace Ui {
class LoginDialog;
}

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog();

    // using this function main window gives me the username and password vectors
    void setUserDatabase(std::vector<QString>* un,
                         std::vector<QString>* pw);

private slots:
    void on_cbShowPassword_toggled(bool checked);  // show/hide the password
    void on_btnClearLogin_clicked(); // clear the text fields
    void on_btnLoginConfirm_clicked(); // try to log in

private:
    Ui::LoginDialog *ui; // lets me access the login window widgets

    // pointers to username and password vectors from MainWindow
    std::vector<QString>* usernames;
    std::vector<QString>* passwords;

    int loginAttempts = 0; // count failed login attempts (max 3)
};

#endif




