#pragma once
#include <QDialog>
#include <QString>

class QLineEdit;
class QPushButton;

class LoginDialog : public QDialog {
    Q_OBJECT
public:
    explicit LoginDialog(QWidget* parent = nullptr);

    // Accessors for the logged-in user
    QString username() const;
    QString role() const;

private slots:
    void attemptLogin();

private:
    QLineEdit* userEdit;     // username input
    QLineEdit* passEdit;     // password input
    QPushButton* loginBtn;   // login button
    QString loggedRole;      // cashier or admin
};
