#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <vector>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE


class LoginDialog;
class RegisterDialog;

class MainWindow : public QMainWindow
{
    Q_OBJECT // this lets the window use Qt features like signals/slots

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();


    std::vector<QString> usernames;
    std::vector<QString> passwords;

private slots:
    // these functions run when the buttons on the main window are clicked
    void on_btnLogin_clicked();
    void on_btnRegister_clicked();

private:
    Ui::MainWindow *ui; // lets us access the widgets from the .ui file
};

#endif





