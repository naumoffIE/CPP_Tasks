#pragma once

#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QStatusBar>
#include "database.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onAdd();
    void onEdit();
    void onDelete();
    void onSearch(const QString &text);
    void onSelectionChanged();

private:
    void setupUi();
    void setupToolBar();
    void loadContacts(const QList<Contact> &list);
    void refreshTable();
    int  selectedContactId() const;

    Database       m_db;
    QTableWidget  *m_table;
    QLineEdit     *m_searchBox;
    QPushButton   *m_btnAdd;
    QPushButton   *m_btnEdit;
    QPushButton   *m_btnDelete;
    QLabel        *m_statusLabel;
};
