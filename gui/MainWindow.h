#pragma once
#include <QMainWindow>
#include <memory>
#include "CityGrid.h"

class QLineEdit;
class QTableWidget;
class QPlainTextEdit;
class QLabel;

// GUI front-end. It does NOT touch the AVL/BST/Hash/Heap directly: it sends
// the same text commands the console program understands to CityGrid and
// shows the result (console tab + tables). So GUI behaviour == assignment behaviour.
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void browseJunctions();
    void browseIncidents();
    void loadFiles();
    void runTyped();
    void requestSelected();
    void closeSelected();
    void priorityNext();
    void priorityServe();

private:
    QString exec(const QString& script);   // run script text, return captured cout
    void run(const QString& script);       // exec + show in console + refresh tables
    void refresh();                        // rebuild tables from CITY_LIST / INC_LIST
    int  selectedIncidentId() const;       // -1 if nothing selected

    std::unique_ptr<CityGrid> grid_;
    QLineEdit* jEdit_;
    QLineEdit* iEdit_;
    QLineEdit* cmdEdit_;
    QTableWidget* jTable_;
    QTableWidget* iTable_;
    QPlainTextEdit* console_;
    QLabel* status_;
};
