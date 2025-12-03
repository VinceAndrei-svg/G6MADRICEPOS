#ifndef REPORTDIALOG_H
#define REPORTDIALOG_H

#include <QDialog>
#include <QTableWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QMessageBox>
#include <QFileDialog>
#include <QPrinter>
#include <QTextDocument>
#include <QFont>
#include <QPageSize>
#include <QDir>

class ReportDialog : public QDialog {
    Q_OBJECT

public:
    explicit ReportDialog(QWidget* parent = nullptr, const QString& connName = "login_connection");

private slots:
    void loadDailyReport();   // ✅ loads today's sales
    void exportPdf();         // ✅ exports report to PDF

private:
    QTableWidget* reportTable;  // shows itemized sales
    QLabel* totalLabel;         // shows total sales summary
    QPushButton* pdfBtn;        // export PDF button
    QString dbConnName;         // database connection name
};

#endif // REPORTDIALOG_H
