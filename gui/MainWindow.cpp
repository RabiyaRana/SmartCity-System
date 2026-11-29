#include "MainWindow.h"

#include <QFileDialog>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QStatusBar>
#include <QTableWidget>
#include <QTabWidget>
#include <QVBoxLayout>

#include <fstream>
#include <iostream>
#include <sstream>

namespace {
QTableWidget* makeTable(const QStringList& headers) {
    auto* t = new QTableWidget(0, headers.size());
    t->setHorizontalHeaderLabels(headers);
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setSelectionMode(QAbstractItemView::SingleSelection);
    t->horizontalHeader()->setStretchLastSection(true);
    t->verticalHeader()->setVisible(false);
    return t;
}
void addRow(QTableWidget* t, const QStringList& cells) {
    int r = t->rowCount();
    t->insertRow(r);
    for (int c = 0; c < cells.size(); ++c) t->setItem(r, c, new QTableWidgetItem(cells[c]));
}
QString after(const QString& s) { return s.mid(s.indexOf('=') + 1); }   // "key=value" -> value
}

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), grid_(new CityGrid) {
    setWindowTitle("TGS CityGrid Operations Center");
    auto* central = new QWidget;
    auto* root = new QVBoxLayout(central);

    // ---- file loading row
    jEdit_ = new QLineEdit; jEdit_->setPlaceholderText("junctions file");
    iEdit_ = new QLineEdit; iEdit_->setPlaceholderText("incidents file");
    auto* bj = new QPushButton("Browse...");
    auto* bi = new QPushButton("Browse...");
    auto* load = new QPushButton("Load files");
    auto* fileRow = new QHBoxLayout;
    fileRow->addWidget(new QLabel("Junctions:")); fileRow->addWidget(jEdit_); fileRow->addWidget(bj);
    fileRow->addWidget(new QLabel("Incidents:"));  fileRow->addWidget(iEdit_); fileRow->addWidget(bi);
    fileRow->addWidget(load);
    root->addLayout(fileRow);

    // ---- tabs
    jTable_ = makeTable({"ID", "Name", "Type"});
    iTable_ = makeTable({"ID", "Junction", "Category", "Severity", "Time", "Status"});
    console_ = new QPlainTextEdit;
    console_->setReadOnly(true);
    console_->setFont(QFont("monospace"));
    auto* tabs = new QTabWidget;
    tabs->addTab(iTable_, "Incidents");
    tabs->addTab(jTable_, "Junctions");
    tabs->addTab(console_, "Console");
    root->addWidget(tabs, 1);

    // ---- priority desk buttons
    auto* bReq = new QPushButton("REQUEST selected");
    auto* bClose = new QPushButton("CLOSE selected");
    auto* bNext = new QPushButton("PRIORITY_NEXT");
    auto* bServe = new QPushButton("PRIORITY_SERVE");
    auto* deskRow = new QHBoxLayout;
    deskRow->addWidget(bReq); deskRow->addWidget(bClose);
    deskRow->addStretch(); deskRow->addWidget(bNext); deskRow->addWidget(bServe);
    root->addLayout(deskRow);

    // ---- command line
    cmdEdit_ = new QLineEdit;
    cmdEdit_->setPlaceholderText("type a command, e.g.  INC_REPORT 201 1 FIRE 4 500   (Enter to run)");
    auto* bRun = new QPushButton("Run");
    auto* cmdRow = new QHBoxLayout;
    cmdRow->addWidget(cmdEdit_, 1); cmdRow->addWidget(bRun);
    root->addLayout(cmdRow);

    status_ = new QLabel("Load the two data files to begin.");
    statusBar()->addWidget(status_);
    setCentralWidget(central);

    connect(bj, &QPushButton::clicked, this, &MainWindow::browseJunctions);
    connect(bi, &QPushButton::clicked, this, &MainWindow::browseIncidents);
    connect(load, &QPushButton::clicked, this, &MainWindow::loadFiles);
    connect(bRun, &QPushButton::clicked, this, &MainWindow::runTyped);
    connect(cmdEdit_, &QLineEdit::returnPressed, this, &MainWindow::runTyped);
    connect(bReq, &QPushButton::clicked, this, &MainWindow::requestSelected);
    connect(bClose, &QPushButton::clicked, this, &MainWindow::closeSelected);
    connect(bNext, &QPushButton::clicked, this, &MainWindow::priorityNext);
    connect(bServe, &QPushButton::clicked, this, &MainWindow::priorityServe);
}

// Temporarily redirect std::cout into a string while the engine runs.
QString MainWindow::exec(const QString& script) {
    std::istringstream in(script.toStdString());
    std::ostringstream out;
    std::streambuf* old = std::cout.rdbuf(out.rdbuf());
    grid_->runScript(in);
    std::cout.rdbuf(old);
    return QString::fromStdString(out.str());
}

void MainWindow::run(const QString& script) {
    console_->appendPlainText(exec(script).trimmed());
    refresh();
}

void MainWindow::refresh() {
    const QString out = exec("CITY_LIST\nINC_LIST\nPRIORITY_COUNT\nHASH_STATS");
    jTable_->setRowCount(0);
    iTable_->setRowCount(0);
    QString pending = "0", hash;
    const QStringList lines = out.split('\n', Qt::SkipEmptyParts);
    for (const QString& ln : lines) {
        const QStringList p = ln.split(' ');
        if (ln.startsWith("JUNCTION ") && p.size() >= 4) {
            // JUNCTION <id> <name possibly with spaces> <type>
            addRow(jTable_, {p[1], p.mid(2, p.size() - 3).join(' '), p.last()});
        } else if (ln.startsWith("INCIDENT ") && p.size() >= 7) {
            // INCIDENT <id> junction=.. category=.. severity=.. time=.. status=..
            addRow(iTable_, {p[1], after(p[2]), after(p[3]), after(p[4]), after(p[5]), after(p[6])});
        } else if (ln.startsWith("PENDING ")) {
            pending = ln.mid(8);
        } else if (ln.startsWith("HASH ")) {
            hash = ln.mid(5);
        }
    }
    status_->setText(QString("Junctions: %1   Incidents: %2   Pending: %3   Hash: %4")
                         .arg(jTable_->rowCount()).arg(iTable_->rowCount()).arg(pending, hash));
}

int MainWindow::selectedIncidentId() const {
    const int r = iTable_->currentRow();
    if (r < 0 || !iTable_->item(r, 0)) return -1;
    return iTable_->item(r, 0)->text().toInt();
}

void MainWindow::browseJunctions() {
    QString f = QFileDialog::getOpenFileName(this, "Junctions file");
    if (!f.isEmpty()) jEdit_->setText(f);
}
void MainWindow::browseIncidents() {
    QString f = QFileDialog::getOpenFileName(this, "Incidents file");
    if (!f.isEmpty()) iEdit_->setText(f);
}

void MainWindow::loadFiles() {
    const std::string jn = jEdit_->text().toStdString();
    const std::string in = iEdit_->text().toStdString();
    std::ifstream jf(jn), inf(in);
    if (!jf) { QMessageBox::warning(this, "Error", "Cannot open junctions file"); return; }
    if (!inf) { QMessageBox::warning(this, "Error", "Cannot open incidents file"); return; }

    grid_.reset(new CityGrid);     // fresh, empty system (old one is freed by its destructors)
    console_->clear();

    std::ostringstream out;
    std::streambuf* old = std::cout.rdbuf(out.rdbuf());
    grid_->loadJunctions(jn, jf);
    grid_->loadIncidents(in, inf);
    std::cout.rdbuf(old);
    console_->appendPlainText(QString::fromStdString(out.str()).trimmed());
    refresh();
}

void MainWindow::runTyped() {
    const QString cmd = cmdEdit_->text().trimmed();
    if (cmd.isEmpty()) return;
    run(cmd);
    cmdEdit_->clear();
}

void MainWindow::requestSelected() {
    int id = selectedIncidentId();
    if (id < 0) { QMessageBox::information(this, "REQUEST", "Select an incident first."); return; }
    run(QString("REQUEST %1").arg(id));
}
void MainWindow::closeSelected() {
    int id = selectedIncidentId();
    if (id < 0) { QMessageBox::information(this, "CLOSE", "Select an incident first."); return; }
    run(QString("INC_CLOSE %1").arg(id));
}
void MainWindow::priorityNext()  { run("PRIORITY_NEXT"); }
void MainWindow::priorityServe() { run("PRIORITY_SERVE"); }
