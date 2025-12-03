#include <QApplication>
#include <QSqlDatabase>
#include <QSqlError>
#include <QCoreApplication>
#include <QDebug>
#include "LoginDialog.h"
#include "MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    // Open database before showing login dialog
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "login_connection");
    QString dbPath = QCoreApplication::applicationDirPath() + "/pos.db";
    db.setDatabaseName(dbPath);

    if (!db.open()) {
        qDebug() << "DB Error:" << db.lastError().text();
        return 1; // exit if DB fails
    }

    // Show login dialog
    LoginDialog login;
    if (login.exec() == QDialog::Accepted) {
        // Launch cashier dashboard
        MainWindow w;
        w.show();
        return a.exec();
    }

    return 0;
}
