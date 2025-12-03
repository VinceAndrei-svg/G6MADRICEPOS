#include "MainWindow.h"
#include "LoginDialog.h"
#include "ReceiptDialog.h"
#include "ReportDialog.h"
#include "MenuMgmtDialog.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QHeaderView>
#include <QCoreApplication>
#include <QAbstractItemView>
#include <QDateTime>
#include <QApplication>
#include <QLabel>
#include <QDebug>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTimer>
#include <QSplitter>
#include <QIcon>
#include <QScrollArea>

// Helper: absolute path to db inside app bundle
static QString appDbPath() {
    return QCoreApplication::applicationDirPath() + "/pos.db";
}

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    // Unique connection name per window
    dbConnName = QString("madricedb_%1").arg(reinterpret_cast<qulonglong>(this));

    setupUi();
    if (!openDb()) {
        qDebug() << "Database failed to open!";
        return;
    }
    loadMenu();
}

MainWindow::~MainWindow() {
    if (QSqlDatabase::contains(dbConnName)) {
        QSqlDatabase db = QSqlDatabase::database(dbConnName);
        if (db.isOpen()) db.close();
    }
}

void MainWindow::setupUi() {
    central = new QWidget(this);
    setCentralWidget(central);
    setWindowTitle("MadRice POS");

    // ===== Banner =====
    auto bannerLayout = new QHBoxLayout();
    auto bannerIcon = new QLabel("🍚");
    bannerIcon->setStyleSheet("font-size: 24px;");
    auto bannerText = new QLabel("MadRice POS");
    bannerText->setStyleSheet("font-size: 20px; font-weight: bold; color: #FFD700;");
    bannerLayout->addWidget(bannerIcon);
    bannerLayout->addWidget(bannerText);
    bannerLayout->addStretch();

    auto bannerWidget = new QWidget();
    bannerWidget->setLayout(bannerLayout);
    bannerWidget->setStyleSheet("border-bottom: 1px solid #FFD700; padding: 8px;");

    // ===== Menu Table =====
    menuTable = new QTableWidget(this);
    menuTable->setColumnCount(5);
    menuTable->setHorizontalHeaderLabels({"ID","Name","Category","Size","Price"});
    menuTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    menuTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    menuTable->setSelectionMode(QAbstractItemView::SingleSelection);

    auto menuLayout = new QVBoxLayout();
    auto menuLabel = new QLabel("Menu");
    menuLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
    menuLayout->addWidget(menuLabel);
    menuLayout->addWidget(menuTable);
    auto menuWidget = new QWidget();
    menuWidget->setLayout(menuLayout);

    // ===== Order Table =====
    orderTable = new QTableWidget(this);
    orderTable->setColumnCount(5);
    orderTable->setHorizontalHeaderLabels({"Item","Qty","Unit Price","Line Total","MenuID"});
    orderTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    orderTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    orderTable->setSelectionMode(QAbstractItemView::SingleSelection);

    auto orderLayout = new QVBoxLayout();
    auto orderLabel = new QLabel("Current Order");
    orderLabel->setStyleSheet("font-size: 16px; font-weight: bold;");
    orderLayout->addWidget(orderLabel);
    orderLayout->addWidget(orderTable);
    auto orderWidget = new QWidget();
    orderWidget->setLayout(orderLayout);

    // ===== Controls =====
    qtySpin = new QSpinBox(this);
    qtySpin->setRange(1, 100);
    qtySpin->setValue(1);

    orderType = new QComboBox(this);
    orderType->addItems({"TAKE-OUT","DINE-IN"});

    discountSpin = new QDoubleSpinBox(this);
    discountSpin->setRange(0.0, 100.0);       // allow 0–100%
    discountSpin->setSuffix("%");             // show %
    discountSpin->setDecimals(2);
    discountSpin->setValue(0.0);

    connect(discountSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
        this, &MainWindow::onDiscountChanged);


    addButton       = new QPushButton(QIcon(":/icons/add.png"), "Add Item", this);
    removeButton    = new QPushButton(QIcon(":/icons/remove.png"), "Remove Item", this);
    clearButton     = new QPushButton(QIcon(":/icons/clear.png"), "Clear Order", this);
    finalizeButton  = new QPushButton(QIcon(":/icons/finalize.png"), "Finalize Order", this);
    reportButton    = new QPushButton(QIcon(":/icons/report.png"), "View Reports", this);
    menuMgmtButton  = new QPushButton(QIcon(":/icons/menu.png"), "Manage Menu", this);
    cashierLogoutButton = new QPushButton(QIcon(":/icons/logout.png"), "Logout", this);

    subtotalLabel   = new QLabel("Subtotal: 0.00", this);
    discountLabel   = new QLabel("Discount: 0.00", this);
    totalLabel      = new QLabel("Total: 0.00", this);

    subtotalLabel->setStyleSheet("font-size: 16px;");
    discountLabel->setStyleSheet("font-size: 16px;");
    totalLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #FFD700;");

    auto controlLayout = new QVBoxLayout();
    controlLayout->setSpacing(10);
    controlLayout->setContentsMargins(12, 12, 12, 12);
    controlLayout->addWidget(new QLabel("Qty:"));
    controlLayout->addWidget(qtySpin);
    controlLayout->addWidget(new QLabel("Order Type:"));
    controlLayout->addWidget(orderType);
    controlLayout->addWidget(new QLabel("Discount:"));
    controlLayout->addWidget(discountSpin);
    controlLayout->addSpacing(10);
    controlLayout->addWidget(addButton);
    controlLayout->addWidget(removeButton);
    controlLayout->addWidget(clearButton);
    controlLayout->addWidget(finalizeButton);
    controlLayout->addSpacing(10);
    controlLayout->addWidget(subtotalLabel);
    controlLayout->addWidget(discountLabel);
    controlLayout->addWidget(totalLabel);
    controlLayout->addSpacing(10);
    controlLayout->addWidget(reportButton);
    controlLayout->addWidget(menuMgmtButton);
    controlLayout->addWidget(cashierLogoutButton);
    controlLayout->addStretch();

    auto controlContainer = new QWidget();
    controlContainer->setLayout(controlLayout);

    auto scrollArea = new QScrollArea();
    scrollArea->setWidget(controlContainer);
    scrollArea->setWidgetResizable(true);
    scrollArea->setMinimumWidth(220);

    // ===== Horizontal Splitter =====
    auto hSplitter = new QSplitter(Qt::Horizontal);
    hSplitter->addWidget(menuWidget);
    hSplitter->addWidget(orderWidget);
    hSplitter->addWidget(scrollArea);
    hSplitter->setStretchFactor(0, 2);
    hSplitter->setStretchFactor(1, 3);
    hSplitter->setStretchFactor(2, 2);

    // ===== Vertical Splitter =====
    auto vSplitter = new QSplitter(Qt::Vertical);
    vSplitter->addWidget(bannerWidget);
    vSplitter->addWidget(hSplitter);
    vSplitter->setStretchFactor(0, 0);
    vSplitter->setStretchFactor(1, 1);

    auto mainLayout = new QVBoxLayout();
    mainLayout->addWidget(vSplitter);
    central->setLayout(mainLayout);

    // ===== Signals =====
    connect(addButton, &QPushButton::clicked, this, &MainWindow::addSelectedItem);
    connect(finalizeButton, &QPushButton::clicked, this, &MainWindow::finalizeOrder);
    connect(removeButton, &QPushButton::clicked, this, &MainWindow::removeSelectedItem);
    connect(clearButton,  &QPushButton::clicked, this, &MainWindow::clearOrder);
    connect(reportButton, &QPushButton::clicked, this, [this]() {
    ReportDialog dlg(this, dbConnName);  // pass connection name
    dlg.exec();
});
connect(menuMgmtButton, &QPushButton::clicked, this, [this]() {
    MenuMgmtDialog* dlg = new MenuMgmtDialog(this, dbConnName);

    // 🔑 Connect Manage Menu changes to cashier menu reload
    connect(dlg, &MenuMgmtDialog::menuChanged,
            this, &MainWindow::loadMenu);

    dlg->exec();
    delete dlg; // clean up after dialog closes
});


    connect(cashierLogoutButton, &QPushButton::clicked, this, [this]() {
        if (QSqlDatabase::contains(dbConnName)) {
            QSqlDatabase db = QSqlDatabase::database(dbConnName);
            if (db.isOpen()) db.close();
        }
        QObject::connect(this, &QObject::destroyed, []() {
            auto* login = new LoginDialog();
            login->show();
        });
        this->hide();
        this->deleteLater();
    });

    // ===== Stylesheet =====
    qApp->setStyleSheet(R"(
        QWidget { background-color: #000000; color: #FFFFFF; font-family: 'Segoe UI'; font-size: 14px; }
        QTableWidget { background-color: #1a1a1a; alternate-background-color: #2a2a2a; gridline-color: #FFD700; color: #FFFFFF; }
        QHeaderView::section { background-color: #FFD700; color: #000000; font-weight: bold; padding: 4px; border: 1px solid #000000; }
        QLabel { font-size: 14px; font-weight: normal; }
        QPushButton { background-color: #FFD700; color: #000000; font-weight: bold; border-radius: 6px; padding: 6px 12px; }
        QPushButton:hover { background-color: #FFC300; }
        QComboBox, QSpinBox { background-color: #FFFFFF; color: #000000; border: 1px solid #FFD700; padding: 4px; }
        QComboBox QAbstractItemView { background-color: #FFFFFF; color: #000000; selection-background-color: #FFD700; selection-color: #000000; }
        QScrollArea { background-color: #000000; }
    )");
}

bool MainWindow::openDb() {
    if (QSqlDatabase::contains(dbConnName)) {
        QSqlDatabase existing = QSqlDatabase::database(dbConnName);
        if (!existing.isOpen()) {
            existing.setDatabaseName(appDbPath());
            if (!existing.open()) {
                QMessageBox::critical(this, "Database Error", existing.lastError().text());
                return false;
            }
        }
        return true;
    }

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", dbConnName);
    db.setDatabaseName(appDbPath());

    qDebug() << "Trying to open database at:" << appDbPath();

    if (!db.open()) {
        QMessageBox::critical(this, "Database Error", db.lastError().text());
        return false;
    }

    qDebug() << "Database opened successfully!";
    return true;
}

void MainWindow::loadMenu() {
    QSqlQuery q(QSqlDatabase::database(dbConnName));
    if (!q.exec("SELECT id,name,category,size,base_price FROM menu_items WHERE active=1 ORDER BY id;")) {
        QMessageBox::critical(this, "Load Menu Failed", q.lastError().text());
        return;
    }

    menuTable->setRowCount(0);
    int row = 0;
    while (q.next()) {
        menuTable->insertRow(row);
        menuTable->setItem(row, 0, new QTableWidgetItem(QString::number(q.value(0).toInt())));
        menuTable->setItem(row, 1, new QTableWidgetItem(q.value(1).toString()));
        menuTable->setItem(row, 2, new QTableWidgetItem(q.value(2).toString()));
        menuTable->setItem(row, 3, new QTableWidgetItem(q.value(3).toString()));
        menuTable->setItem(row, 4, new QTableWidgetItem(QString::number(q.value(4).toDouble(), 'f', 2)));
        row++;
    }
}

void MainWindow::addSelectedItem() {
    auto sel = menuTable->selectionModel()->selectedRows();
    if (sel.isEmpty()) {
        QMessageBox::information(this, "No Selection", "Select a menu item first.");
        return;
    }
    int r = sel.first().row();
    int id = menuTable->item(r, 0)->text().toInt();
    QString name = menuTable->item(r, 1)->text();
    QString size = menuTable->item(r, 3)->text();
    double price = menuTable->item(r, 4)->text().toDouble();
    int qty = qtySpin->value();

    // If already exists in order, bump qty
    for (int orow = 0; orow < orderTable->rowCount(); ++orow) {
        int existingId = orderTable->item(orow, 4)->text().toInt();
        if (existingId == id) {
            int existingQty = orderTable->item(orow, 1)->text().toInt();
            existingQty += qty;
            double line = existingQty * price;
            orderTable->setItem(orow, 1, new QTableWidgetItem(QString::number(existingQty)));
            orderTable->setItem(orow, 3, new QTableWidgetItem(QString::number(line, 'f', 2)));
            refreshTotals();
            return;
        }
    }

    // Otherwise add new row
    int orderRow = orderTable->rowCount();
    orderTable->insertRow(orderRow);
    orderTable->setItem(orderRow, 0, new QTableWidgetItem(name + " " + size));
    orderTable->setItem(orderRow, 1, new QTableWidgetItem(QString::number(qty)));
    orderTable->setItem(orderRow, 2, new QTableWidgetItem(QString::number(price, 'f', 2)));
    orderTable->setItem(orderRow, 3, new QTableWidgetItem(QString::number(qty * price, 'f', 2)));
    orderTable->setItem(orderRow, 4, new QTableWidgetItem(QString::number(id)));

    refreshTotals();
}

void MainWindow::onDiscountChanged(double value) {
    discountRate = value / 100.0;   // convert % to fraction
    refreshTotals();
}


void MainWindow::refreshTotals() {
    subtotal = 0.0;
    for (int r = 0; r < orderTable->rowCount(); ++r) {
        subtotal += orderTable->item(r, 3)->text().toDouble();
    }
    discount = subtotal * discountRate;
    total = subtotal - discount;

    subtotalLabel->setText(QString("Subtotal: %1").arg(QString::number(subtotal, 'f', 2)));
    discountLabel->setText(QString("Discount: %1 (%2%)")
        .arg(QString::number(discount, 'f', 2))
        .arg(QString::number(discountRate * 100, 'f', 2)));
    totalLabel->setText(QString("Total: %1").arg(QString::number(total, 'f', 2)));
}


void MainWindow::finalizeOrder() {
    if (orderTable->rowCount() == 0) {
        QMessageBox::information(this, "No Items", "Add items to the order first.");
        return;
    }

    auto reply = QMessageBox::question(
        this,
        "Confirm Finalize",
        "Are you sure you want to finalize this order?",
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );
    if (reply != QMessageBox::Yes) return;

    QSqlDatabase db = QSqlDatabase::database(dbConnName);
    QSqlQuery q(db);

    if (!q.exec("BEGIN TRANSACTION;")) {
        QMessageBox::critical(this, "Transaction Error", q.lastError().text());
        return;
    }

    q.prepare("INSERT INTO orders (order_type, subtotal, discount_amount, total) VALUES (?, ?, ?, ?);");
    q.addBindValue(orderType->currentText());
    q.addBindValue(subtotal);
    q.addBindValue(discount);
    q.addBindValue(total);

    if (!q.exec()) {
        QMessageBox::critical(this, "Insert Order Failed", q.lastError().text());
        q.exec("ROLLBACK;");
        return;
    }
    int orderId = q.lastInsertId().toInt();

    q.prepare("INSERT INTO order_items (order_id, menu_item_id, description, quantity, unit_price, line_total) "
              "VALUES (?, ?, ?, ?, ?, ?);");
    for (int r = 0; r < orderTable->rowCount(); ++r) {
        int menuId = orderTable->item(r, 4)->text().toInt();
        QString desc = orderTable->item(r, 0)->text();
        int qty = orderTable->item(r, 1)->text().toInt();
        double unit = orderTable->item(r, 2)->text().toDouble();
        double line = orderTable->item(r, 3)->text().toDouble();

        q.addBindValue(orderId);
        q.addBindValue(menuId);
        q.addBindValue(desc);
        q.addBindValue(qty);
        q.addBindValue(unit);
        q.addBindValue(line);

        if (!q.exec()) {
            QMessageBox::critical(this, "Insert Item Failed", q.lastError().text());
            q.exec("ROLLBACK;");
            return;
        }
    }

    if (!q.exec("COMMIT;")) {
        QMessageBox::critical(this, "Commit Failed", q.lastError().text());
        return;
    }

    QString text = receiptText(orderId);
    ReceiptDialog dlg(text, this);
    dlg.exec();

    orderTable->setRowCount(0);
    refreshTotals();
}

QString MainWindow::receiptText(int orderId) const {
    QString text;
    text += "MadRice POS Receipt\n";
    text += "Order ID: " + QString::number(orderId) + "\n";
    text += "Date: " + QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") + "\n";
    text += "Type: " + orderType->currentText() + "\n";
    text += "Discount: " + QString::number(discountSpin->value(), 'f', 2) + "%\n";
    text += "----------------------------------------\n";
    for (int r = 0; r < orderTable->rowCount(); ++r) {
        QString item = orderTable->item(r, 0)->text();
        int qty = orderTable->item(r, 1)->text().toInt();
        double unit = orderTable->item(r, 2)->text().toDouble();
        double line = orderTable->item(r, 3)->text().toDouble();
        text += QString("%1 x%2 @ %3 = %4\n")
                    .arg(item)
                    .arg(qty)
                    .arg(QString::number(unit, 'f', 2))
                    .arg(QString::number(line, 'f', 2));
    }
    text += "----------------------------------------\n";
    text += "Subtotal: " + QString::number(subtotal, 'f', 2) + "\n";
    text += "Discount: " + QString::number(discount, 'f', 2) + "\n";
    text += "Total:    " + QString::number(total, 'f', 2) + "\n";
    text += "Thank you!\n";
    return text;
}

void MainWindow::removeSelectedItem() {
    auto sel = orderTable->selectionModel()->selectedRows();
    if (sel.isEmpty()) {
        QMessageBox::information(this, "No Selection", "Select an order item to remove.");
        return;
    }
    int row = sel.first().row();
    orderTable->removeRow(row);
    refreshTotals();
}

void MainWindow::clearOrder() {
    orderTable->setRowCount(0);
    refreshTotals();
}
