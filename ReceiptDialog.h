#pragma once
#include <QDialog>
#include <QString>
#include <QTextEdit>
#include <QPushButton>
#include <QPrinter>
#include <QFileDialog>
#include <QMessageBox>
#include <QTextDocument>
#include <QFont>
#include <QPageSize>

class ReceiptDialog : public QDialog {
    Q_OBJECT
public:
    explicit ReceiptDialog(const QString& text, QWidget* parent = nullptr);

private slots:
    void onPrint();
    void onExportPdf();

private:
    QTextEdit* preview;        // shows receipt preview
    QPushButton* printBtn;     // print button
    QPushButton* pdfBtn;       // export PDF button
    QPushButton* closeBtn;     // close dialog button
    QString receiptContent;    // stores the receipt text for printing/export
};
