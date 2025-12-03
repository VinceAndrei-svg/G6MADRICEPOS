#ifndef MENUMGMTDIALOG_H
#define MENUMGMTDIALOG_H

#include <QDialog>
#include <QTableWidget>
#include <QPushButton>
#include <QTableWidgetItem>

class MenuMgmtDialog : public QDialog {
    Q_OBJECT

public:
    explicit MenuMgmtDialog(QWidget* parent = nullptr, const QString& connName = "login_connection");

signals:
    void menuChanged();   // ✅ emitted whenever Add/Edit/Delete/Update happens

private slots:
    void loadMenuItems();
    void addItem();
    void editItem();
    void deleteItem();
    void updateItemFromTable(QTableWidgetItem* item);

private:
    QTableWidget* menuTable;
    QPushButton* addBtn;
    QPushButton* editBtn;
    QPushButton* deleteBtn;
    bool suppressItemChanged = false; // ✅ prevents recursive updates during load
    QString dbConnName;               // ✅ database connection name
};

#endif // MENUMGMTDIALOG_H
