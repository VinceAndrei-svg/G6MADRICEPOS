#include "MenuMgmtDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QMessageBox>
#include <QAbstractItemView>
#include <QSqlDatabase>

MenuMgmtDialog::MenuMgmtDialog(QWidget* parent, const QString& connName)
    : QDialog(parent), dbConnName(connName) {
    setWindowTitle("Menu Management");
    resize(700, 480);

    menuTable = new QTableWidget(this);
    menuTable->setColumnCount(5);
    menuTable->setHorizontalHeaderLabels({"ID", "Name", "Category", "Size", "Price"});
    menuTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // Inline editing by double-click
    menuTable->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::SelectedClicked);

    // Buttons
    addBtn    = new QPushButton("Add Item", this);
    editBtn   = new QPushButton("Edit Item", this);
    deleteBtn = new QPushButton("Delete Item", this);

    auto btnRow = new QHBoxLayout();
    btnRow->addWidget(addBtn);
    btnRow->addWidget(editBtn);
    btnRow->addWidget(deleteBtn);
    btnRow->addStretch();

    auto layout = new QVBoxLayout();
    layout->addWidget(menuTable);
    layout->addLayout(btnRow);
    setLayout(layout);

    connect(addBtn,    &QPushButton::clicked, this, &MenuMgmtDialog::addItem);
    connect(editBtn,   &QPushButton::clicked, this, &MenuMgmtDialog::editItem);
    connect(deleteBtn, &QPushButton::clicked, this, &MenuMgmtDialog::deleteItem);
    connect(menuTable, &QTableWidget::itemChanged, this, &MenuMgmtDialog::updateItemFromTable);

    loadMenuItems();
}

void MenuMgmtDialog::loadMenuItems() {
    suppressItemChanged = true; // prevent itemChanged while populating
    menuTable->setRowCount(0);

    QSqlDatabase db = QSqlDatabase::database(dbConnName);
    QSqlQuery q(db);
    if (!q.exec("SELECT id, name, category, size, base_price FROM menu_items ORDER BY id;")) {
        QMessageBox::critical(this, "Error", "Failed to load menu: " + q.lastError().text());
        suppressItemChanged = false;
        return;
    }

    int row = 0;
    while (q.next()) {
        menuTable->insertRow(row);

        // ID (read-only)
        auto idItem = new QTableWidgetItem(QString::number(q.value(0).toInt()));
        idItem->setFlags(idItem->flags() & ~Qt::ItemIsEditable);
        menuTable->setItem(row, 0, idItem);

        // Editable fields
        menuTable->setItem(row, 1, new QTableWidgetItem(q.value(1).toString())); // name
        menuTable->setItem(row, 2, new QTableWidgetItem(q.value(2).toString())); // category
        menuTable->setItem(row, 3, new QTableWidgetItem(q.value(3).toString())); // size
        menuTable->setItem(row, 4, new QTableWidgetItem(QString::number(q.value(4).toDouble(), 'f', 2))); // price

        row++;
    }
    suppressItemChanged = false;
}

void MenuMgmtDialog::addItem() {
    QSqlDatabase db = QSqlDatabase::database(dbConnName);
    QSqlQuery q(db);
    q.prepare("INSERT INTO menu_items (name, category, size, base_price) VALUES (?, ?, ?, ?);");
    q.addBindValue("New Item");
    q.addBindValue("Category");
    q.addBindValue("Regular");
    q.addBindValue(0.0);

    if (!q.exec()) {
        QMessageBox::critical(this, "Error", "Failed to add item: " + q.lastError().text());
        return;
    }

    loadMenuItems();
    emit menuChanged();   // ✅ notify MainWindow

    // Focus and let user edit the newly added item inline
    int newRow = menuTable->rowCount() - 1;
    menuTable->setCurrentCell(newRow, 1);
    menuTable->editItem(menuTable->item(newRow, 1));
}

void MenuMgmtDialog::editItem() {
    auto sel = menuTable->selectionModel()->selectedRows();
    if (sel.isEmpty()) {
        QMessageBox::information(this, "No selection", "Select a row to edit.");
        return;
    }
    int row = sel.first().row();

    // Put name cell into edit mode; user can tab across other cells
    menuTable->setCurrentCell(row, 1);
    menuTable->editItem(menuTable->item(row, 1));

    emit menuChanged();   // ✅ notify MainWindow
}

void MenuMgmtDialog::deleteItem() {
    auto sel = menuTable->selectionModel()->selectedRows();
    if (sel.isEmpty()) {
        QMessageBox::information(this, "No selection", "Select a row to delete.");
        return;
    }
    int row = sel.first().row();
    int id = menuTable->item(row, 0)->text().toInt();
    QString name = menuTable->item(row, 1)->text();

    auto reply = QMessageBox::question(
        this,
        "Confirm Delete",
        QString("Delete item %1 (ID %2)? This cannot be undone.")
            .arg(name)
            .arg(id),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );
    if (reply != QMessageBox::Yes) return;

    QSqlDatabase db = QSqlDatabase::database(dbConnName);
    QSqlQuery q(db);
    q.prepare("DELETE FROM menu_items WHERE id=?;");
    q.addBindValue(id);

    if (!q.exec()) {
        QMessageBox::critical(this, "Error", "Failed to delete item: " + q.lastError().text());
        return;
    }

    loadMenuItems();
    emit menuChanged();   // ✅ notify MainWindow
    QMessageBox::information(this, "Deleted", QString("Item %1 (ID %2) was deleted.").arg(name).arg(id));
}

void MenuMgmtDialog::updateItemFromTable(QTableWidgetItem* item) {
    if (suppressItemChanged) return; // ignore changes during load

    int row = item->row();
    int id = menuTable->item(row, 0)->text().toInt();

    QString name     = menuTable->item(row, 1)->text();
    QString category = menuTable->item(row, 2)->text();
    QString size     = menuTable->item(row, 3)->text();
    double price     = menuTable->item(row, 4)->text().toDouble();

    QSqlDatabase db = QSqlDatabase::database(dbConnName);
    QSqlQuery q(db);
    q.prepare("UPDATE menu_items SET name=?, category=?, size=?, base_price=? WHERE id=?;");
    q.addBindValue(name);
    q.addBindValue(category);
    q.addBindValue(size);
    q.addBindValue(price);
    q.addBindValue(id);

    if (!q.exec()) {
        QMessageBox::critical(this, "Error", "Failed to update item: " + q.lastError().text());
        return;
    }

    emit menuChanged();   // ✅ notify MainWindow
    // Silent success
}
