#pragma once

#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>        // ✅ needed for orderType
#include <QSpinBox>
#include <QDoubleSpinBox>   // ✅ needed for manual discount
#include <QString>
#include <QWidget>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
    void loadMenu();
    void addSelectedItem();
    void finalizeOrder();
    void onDiscountChanged(double value);   // ✅ updated for manual discount
    void removeSelectedItem();
    void clearOrder();

private:
    void setupUi();
    bool openDb();
    void refreshTotals();
    QString receiptText(int orderId) const;

    // Unique DB connection name per window
    QString dbConnName;

    // UI
    QWidget* central = nullptr;
    QWidget* cashierPanel = nullptr;
    QTableWidget* menuTable = nullptr;
    QTableWidget* orderTable = nullptr;
    QComboBox* orderType = nullptr;         // ✅ dine-in/take-out
    QSpinBox* qtySpin = nullptr;
    QDoubleSpinBox* discountSpin = nullptr; // ✅ manual discount percentage
    QPushButton* addButton = nullptr;
    QPushButton* finalizeButton = nullptr;
    QPushButton* removeButton = nullptr;
    QPushButton* clearButton = nullptr;
    QPushButton* cashierLogoutButton = nullptr;
    QLabel* subtotalLabel = nullptr;
    QLabel* discountLabel = nullptr;
    QLabel* totalLabel = nullptr;

    // Extra features
    QPushButton* reportButton = nullptr;
    QPushButton* menuMgmtButton = nullptr;

    // State
    double subtotal = 0.0;
    double discount = 0.0;
    double total = 0.0;
    double discountRate = 0.0;
};
