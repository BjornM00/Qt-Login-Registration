#ifndef REGISTERDIALOG_H
#define REGISTERDIALOG_H

#include <QDialog>
#include <vector>

namespace Ui {
class RegisterDialog;
}

class RegisterDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RegisterDialog(QWidget *parent = nullptr);
    ~RegisterDialog();

    void setUserDatabase(std::vector<QString>* un,
                         std::vector<QString>* pw);

private slots:
    void on_btnSubmit_clicked();

private:
    Ui::RegisterDialog *ui;

    // pointers to shared vectors
    std::vector<QString>* usernames;
    std::vector<QString>* passwords;
};

#endif
