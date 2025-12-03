#include "ReportDialog.h"
#include <QVBoxLayout>
#include <QHeaderView>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlDatabase>
#include <QDebug>
#include <QMessageBox>
#include <QLabel>
#include <QPushButton>
#include <QFileDialog>
#include <QPrinter>
#include <QTextDocument>
#include <QFont>
#include <QPageSize>
#include <QDir>

ReportDialog::ReportDialog(QWidget* parent, const QString& connName)
    : QDialog(parent), dbConnName(connName) {
    setWindowTitle("Daily Sales Report");
    resize(700, 500);

    reportTable = new QTableWidget(this);
    reportTable->setColumnCount(4);
    reportTable->setHorizontalHeaderLabels({"Item", "Qty Sold", "Total Sales", "Order Time"});
    reportTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    totalLabel = new QLabel("Total Sales: ₱0.00", this);
    totalLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #FFD700; padding: 8px;");

    pdfBtn = new QPushButton("Export as PDF", this);
    pdfBtn->setStyleSheet("background-color: #FFD700; color: #000000; font-weight: bold; "
                          "padding: 6px 12px; border-radius: 6px;");
    connect(pdfBtn, &QPushButton::clicked, this, &ReportDialog::exportPdf);

    auto layout = new QVBoxLayout();
    layout->addWidget(reportTable);
    layout->addWidget(totalLabel);
    layout->addWidget(pdfBtn);
    setLayout(layout);

    loadDailyReport();
}

void ReportDialog::loadDailyReport() {
    reportTable->setRowCount(0);
    QSqlDatabase db = QSqlDatabase::database(dbConnName);
    if (!db.isOpen()) {
        QMessageBox::critical(this, "Error", "Database is not open for reports.");
        return;
    }

    QSqlQuery q(db);
    q.prepare(R"(
        SELECT m.name, oi.quantity, oi.line_total, o.created_at
        FROM order_items oi
        JOIN menu_items m ON oi.menu_item_id = m.id
        JOIN orders o ON oi.order_id = o.id
        WHERE DATE(o.created_at) = DATE('now')
        ORDER BY o.created_at DESC;
    )");

    if (!q.exec()) {
        qDebug() << "Report query error:" << q.lastError().text();
        QMessageBox::critical(this, "Error", "Failed to load report: " + q.lastError().text());
        return;
    }

    double totalSales = 0.0;
    int row = 0;
    while (q.next()) {
        QString item = q.value(0).toString();
        int qty = q.value(1).toInt();
        double total = q.value(2).toDouble();
        QString time = q.value(3).toString();

        reportTable->insertRow(row);
        reportTable->setItem(row, 0, new QTableWidgetItem(item));
        reportTable->setItem(row, 1, new QTableWidgetItem(QString::number(qty)));
        reportTable->setItem(row, 2,
            new QTableWidgetItem(QString("₱%1").arg(QString::number(total, 'f', 2))));
        reportTable->setItem(row, 3, new QTableWidgetItem(time));

        totalSales += total;
        row++;
    }

    if (row == 0) {
        reportTable->insertRow(0);
        reportTable->setItem(0, 0, new QTableWidgetItem("No sales yet today"));
        reportTable->setSpan(0, 0, 1, 4);
    }

    totalLabel->setText(QString("Total Sales: ₱%1").arg(QString::number(totalSales, 'f', 2)));
}

void ReportDialog::exportPdf() {
    QString path = QFileDialog::getSaveFileName(
        this, "Export Sales Report as PDF", QDir::homePath() + "/sales_report.pdf", "PDF Files (*.pdf)");
    if (path.isEmpty()) return;

    QString html;
    html += "<h2 style='color:#FFD700; font-family:Segoe UI;'>MadRice Daily Sales Report</h2>";
    html += "<table border='1' cellspacing='0' cellpadding='4' "
            "style='width:100%; font-family:Segoe UI; font-size:12pt;'>";
    html += "<tr style='background-color:#FFD700; color:#000000;'>"
            "<th>Item</th><th>Qty Sold</th><th>Total Sales</th><th>Order Time</th></tr>";

    for (int row = 0; row < reportTable->rowCount(); ++row) {
        html += "<tr>";
        for (int col = 0; col < reportTable->columnCount(); ++col) {
            QString val = reportTable->item(row, col) ? reportTable->item(row, col)->text() : "";
            html += "<td>" + val + "</td>";
        }
        html += "</tr>";
    }

    html += "</table>";
    html += QString("<h3 style='color:#FFD700;'>%1</h3>").arg(totalLabel->text());

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(path);
    printer.setPageSize(QPageSize(QPageSize::A4));
    printer.setPageMargins(QMarginsF(20, 20, 20, 20));

    QTextDocument doc;
    doc.setDefaultFont(QFont("Segoe UI", 12));
    doc.setHtml(html);
    doc.print(&printer);

    QMessageBox::information(this, "Exported", "Sales report saved to PDF successfully.");
}
