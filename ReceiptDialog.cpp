#include "ReceiptDialog.h"
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPrinter>
#include <QPrintDialog>
#include <QFileDialog>
#include <QApplication>
#include <QTextDocument>
#include <QMessageBox>
#include <QFont>
#include <QPageSize>
#include <QDir>
#include <QRegularExpression>

ReceiptDialog::ReceiptDialog(const QString& text, QWidget* parent)
    : QDialog(parent), receiptContent(text) {
    setWindowTitle("Receipt Preview");
    resize(480, 640);

    // Format receipt text with peso symbol if not already included
    QString formattedText = receiptContent;
    formattedText.replace(QRegularExpression(R"((\d+\.\d{2}))"),
                          "₱\\1");  // prepend ₱ to numbers like 123.45

    preview = new QTextEdit(this);
    preview->setReadOnly(true);
    preview->setText(formattedText);

    printBtn = new QPushButton("Print", this);
    pdfBtn   = new QPushButton("Export PDF", this);
    closeBtn = new QPushButton("Close", this);

    auto btns = new QHBoxLayout();
    btns->addStretch();
    btns->addWidget(printBtn);
    btns->addWidget(pdfBtn);
    btns->addWidget(closeBtn);

    auto layout = new QVBoxLayout();
    layout->addWidget(preview);
    layout->addLayout(btns);
    setLayout(layout);

    connect(printBtn, &QPushButton::clicked, this, &ReceiptDialog::onPrint);
    connect(pdfBtn,   &QPushButton::clicked, this, &ReceiptDialog::onExportPdf);
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);

    // MadRice styling
    qApp->setStyleSheet(qApp->styleSheet() + R"(
        QDialog {
            background-color: #000000;
        }
        QTextEdit {
            background-color: #1a1a1a;
            color: #FFFFFF;
            border: 1px solid #FFD700;
            font-family: 'Segoe UI';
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
}

void ReceiptDialog::onPrint() {
    QPrinter printer(QPrinter::HighResolution);
    QPrintDialog dlg(&printer, this);
    if (dlg.exec() == QDialog::Accepted) {
        QTextDocument doc;
        doc.setDefaultFont(QFont("Segoe UI", 14));   // ✅ readable font
        doc.setPlainText(preview->toPlainText());
        doc.print(&printer);
    }
}

void ReceiptDialog::onExportPdf() {
    QString path = QFileDialog::getSaveFileName(
        this, "Save Receipt as PDF", QDir::homePath() + "/receipt.pdf", "PDF Files (*.pdf)");
    if (path.isEmpty()) return;

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(path);
    printer.setPageSize(QPageSize(QPageSize::A4));
    printer.setPageMargins(QMarginsF(20, 20, 20, 20));

    QTextDocument doc;
    doc.setDefaultFont(QFont("Segoe UI", 14));   // ✅ larger font for readability
    doc.setPlainText(preview->toPlainText());
    doc.print(&printer);

    QMessageBox::information(this, "Exported", "Receipt saved to PDF successfully.");
}
