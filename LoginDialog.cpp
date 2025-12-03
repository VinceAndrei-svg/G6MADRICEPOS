#include "LoginDialog.h"
#include <QLabel>        // ✅ Needed for QLabel
#include <QLineEdit>     // ✅ Needed for QLineEdit
#include <QPushButton>   // ✅ Needed for QPushButton
#include <QVBoxLayout>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

LoginDialog::LoginDialog(QWidget* parent)
    : QDialog(parent) {
    setWindowTitle("MadRice POS Login");
    resize(400, 250);

    // Username + Password fields
    QLabel* userLabel = new QLabel("Username:", this);
    QLabel* passLabel = new QLabel("Password:", this);
    userEdit = new QLineEdit(this);   // ✅ store as member
    passEdit = new QLineEdit(this);   // ✅ store as member
    passEdit->setEchoMode(QLineEdit::Password);

    loginBtn = new QPushButton("Login", this);   // ✅ store as member
    QPushButton* cancelBtn = new QPushButton("Cancel", this);

    auto formLayout = new QGridLayout();
    formLayout->addWidget(userLabel, 0, 0);
    formLayout->addWidget(userEdit, 0, 1);
    formLayout->addWidget(passLabel, 1, 0);
    formLayout->addWidget(passEdit, 1, 1);

    auto btnLayout = new QHBoxLayout();
    btnLayout->addStretch();
    btnLayout->addWidget(loginBtn);
    btnLayout->addWidget(cancelBtn);

    auto mainLayout = new QVBoxLayout();
    QLabel* header = new QLabel("MadRice POS");
    header->setAlignment(Qt::AlignCenter);
    header->setStyleSheet("font-size: 22px; font-weight: bold; color: #FFD700;");
    mainLayout->addWidget(header);
    mainLayout->addLayout(formLayout);
    mainLayout->addLayout(btnLayout);
    setLayout(mainLayout);

    // MadRice theme styling
    setStyleSheet(R"(
        QDialog {
            background-color: #000000;
        }
        QLabel {
            color: #FFD700;
            font-family: 'Segoe UI';
            font-size: 14px;
        }
        QLineEdit {
            background-color: #1a1a1a;
            color: #FFFFFF;
            border: 1px solid #FFD700;
            padding: 6px;
            font-size: 14px;
        }
        QPushButton {
            background-color: #FFD700;
            color: #000000;
            font-weight: bold;
            border-radius: 6px;
            padding: 6px 12px;
        }
        QPushButton:hover {
            background-color: #FFC300;
        }
    )");

    connect(loginBtn, &QPushButton::clicked, this, &LoginDialog::attemptLogin);
    connect(cancelBtn, &QPushButton::clicked, this, &LoginDialog::reject);
}

void LoginDialog::attemptLogin() {
    QSqlDatabase db = QSqlDatabase::database("login_connection");
    if (!db.isOpen()) {
        qDebug() << "Login attempt failed: database is not open!";
        QMessageBox::critical(this, "Login Error", "Database is not open.");
        return;
    }

    QSqlQuery q(db);
    q.prepare("SELECT role FROM users WHERE username=? AND password=?;");
    q.addBindValue(userEdit->text());
    q.addBindValue(passEdit->text());

    if (!q.exec()) {
        qDebug() << "Query error:" << q.lastError().text();
        QMessageBox::critical(this, "Login Error", q.lastError().text());
        return;
    }

    if (q.next()) {
        loggedRole = q.value(0).toString();
        qDebug() << "Login success for user:" << userEdit->text()
                 << "with role:" << loggedRole;
        accept(); // close dialog with success
    } else {
        qDebug() << "Invalid credentials for user:" << userEdit->text();
        QMessageBox::warning(this, "Invalid", "Wrong username or password.");
    }
}

QString LoginDialog::username() const { return userEdit->text(); }
QString LoginDialog::role() const { return loggedRole; }
