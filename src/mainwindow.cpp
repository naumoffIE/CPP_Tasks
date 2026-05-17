#include "mainwindow.h"
#include "contactdialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QHeaderView>
#include <QMessageBox>
#include <QToolBar>
#include <QAction>
#include <QIcon>
#include <QFont>
#include <QApplication>
#include <QPalette>
#include <QFrame>

// ─── Styling ────────────────────────────────────────────────────────────────
static const char *kStyleSheet = R"(
QMainWindow {
    background: #f0f2f5;
}
QToolBar {
    background: #2c3e50;
    border: none;
    spacing: 6px;
    padding: 4px 8px;
}
QToolBar QToolButton {
    color: white;
    background: transparent;
    border: 1px solid transparent;
    border-radius: 6px;
    padding: 6px 14px;
    font-size: 13px;
}
QToolBar QToolButton:hover  { background: #3d5166; border-color: #5d7a96; }
QToolBar QToolButton:pressed{ background: #1a252f; }
QLineEdit#searchBox {
    border: 1px solid #bdc3c7;
    border-radius: 18px;
    padding: 5px 14px;
    font-size: 13px;
    background: white;
    min-width: 220px;
}
QLineEdit#searchBox:focus { border-color: #2980b9; }
QTableWidget {
    background: white;
    alternate-background-color: #f8f9fa;
    gridline-color: #e8ecef;
    border: none;
    font-size: 13px;
    selection-background-color: #d6e8f7;
    selection-color: #1a1a2e;
}
QTableWidget::item { padding: 6px 10px; }
QHeaderView::section {
    background: #2c3e50;
    color: white;
    font-weight: bold;
    font-size: 12px;
    padding: 8px 10px;
    border: none;
    border-right: 1px solid #3d5166;
}
QStatusBar { background: #ecf0f1; font-size: 12px; color: #555; }
QPushButton {
    border-radius: 5px;
    padding: 6px 16px;
    font-size: 13px;
}
QPushButton#addBtn {
    background: #27ae60; color: white; border: none;
}
QPushButton#addBtn:hover  { background: #2ecc71; }
QPushButton#editBtn {
    background: #2980b9; color: white; border: none;
}
QPushButton#editBtn:hover  { background: #3498db; }
QPushButton#deleteBtn {
    background: #c0392b; color: white; border: none;
}
QPushButton#deleteBtn:hover { background: #e74c3c; }
QPushButton:disabled { background: #bdc3c7; color: #7f8c8d; }
)";

// ────────────────────────────────────────────────────────────────────────────

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_db("phonebook.db")
{
    setWindowTitle("📒  Телефонная книга");
    setMinimumSize(800, 520);
    resize(960, 620);
    setStyleSheet(kStyleSheet);

    if (!m_db.open()) {
        QMessageBox::critical(this, "Ошибка БД",
            "Не удалось открыть базу данных:\n" + m_db.lastError());
        QApplication::exit(1);
    }

    setupUi();
    setupToolBar();
    refreshTable();
}

MainWindow::~MainWindow()
{
    m_db.close();
}

// ─── UI setup ───────────────────────────────────────────────────────────────

void MainWindow::setupUi()
{
    auto *central = new QWidget(this);
    setCentralWidget(central);

    // Search bar
    m_searchBox = new QLineEdit(this);
    m_searchBox->setObjectName("searchBox");
    m_searchBox->setPlaceholderText("🔍  Поиск по имени, телефону, email...");
    connect(m_searchBox, &QLineEdit::textChanged, this, &MainWindow::onSearch);

    // Table
    m_table = new QTableWidget(this);
    m_table->setColumnCount(5);
    m_table->setHorizontalHeaderLabels({"Имя", "Телефон", "E-mail", "Адрес", "Заметки"});
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->verticalHeader()->setVisible(false);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setAlternatingRowColors(true);
    m_table->setColumnWidth(0, 200);
    m_table->setColumnWidth(1, 160);
    m_table->setColumnWidth(2, 200);
    m_table->setColumnWidth(3, 200);
    connect(m_table, &QTableWidget::itemSelectionChanged,
            this, &MainWindow::onSelectionChanged);
    connect(m_table, &QTableWidget::cellDoubleClicked,
            this, [this](int, int){ onEdit(); });

    // Buttons
    m_btnAdd    = new QPushButton("➕  Добавить", this);
    m_btnEdit   = new QPushButton("✏️  Изменить", this);
    m_btnDelete = new QPushButton("🗑️  Удалить",  this);
    m_btnAdd->setObjectName("addBtn");
    m_btnEdit->setObjectName("editBtn");
    m_btnDelete->setObjectName("deleteBtn");
    m_btnEdit->setEnabled(false);
    m_btnDelete->setEnabled(false);
    m_btnAdd->setFixedHeight(34);
    m_btnEdit->setFixedHeight(34);
    m_btnDelete->setFixedHeight(34);

    connect(m_btnAdd,    &QPushButton::clicked, this, &MainWindow::onAdd);
    connect(m_btnEdit,   &QPushButton::clicked, this, &MainWindow::onEdit);
    connect(m_btnDelete, &QPushButton::clicked, this, &MainWindow::onDelete);

    // Status label
    m_statusLabel = new QLabel(this);
    statusBar()->addPermanentWidget(m_statusLabel);

    // Layouts
    auto *btnRow = new QHBoxLayout;
    btnRow->setSpacing(8);
    btnRow->addWidget(m_searchBox);
    btnRow->addStretch();
    btnRow->addWidget(m_btnAdd);
    btnRow->addWidget(m_btnEdit);
    btnRow->addWidget(m_btnDelete);

    auto *root = new QVBoxLayout(central);
    root->setContentsMargins(12, 12, 12, 12);
    root->setSpacing(10);
    root->addLayout(btnRow);
    root->addWidget(m_table);
}

void MainWindow::setupToolBar()
{
    // We use the integrated button bar; toolbar stays as a branding strip
    auto *tb = addToolBar("main");
    tb->setMovable(false);

    auto *titleLabel = new QLabel("  📒  Телефонная книга", tb);
    titleLabel->setStyleSheet("color:white; font-size:15px; font-weight:bold;");
    tb->addWidget(titleLabel);
}

// ─── Table helpers ───────────────────────────────────────────────────────────

void MainWindow::loadContacts(const QList<Contact> &list)
{
    m_table->setSortingEnabled(false);
    m_table->setRowCount(list.size());

    for (int row = 0; row < list.size(); ++row) {
        const auto &c = list[row];

        auto makeItem = [](const QString &text) {
            auto *item = new QTableWidgetItem(text);
            item->setFlags(item->flags() & ~Qt::ItemIsEditable);
            return item;
        };

        m_table->setItem(row, 0, makeItem(c.name));
        m_table->setItem(row, 1, makeItem(c.phone));
        m_table->setItem(row, 2, makeItem(c.email));
        m_table->setItem(row, 3, makeItem(c.address));
        m_table->setItem(row, 4, makeItem(c.notes));

        // Store DB id in the first column's UserRole
        m_table->item(row, 0)->setData(Qt::UserRole, c.id);
    }

    m_table->setSortingEnabled(true);
    m_statusLabel->setText(QString("Контактов: %1").arg(list.size()));
}

void MainWindow::refreshTable()
{
    const QString query = m_searchBox ? m_searchBox->text().trimmed() : QString{};
    if (query.isEmpty())
        loadContacts(m_db.getAllContacts());
    else
        loadContacts(m_db.searchContacts(query));

    onSelectionChanged();
}

int MainWindow::selectedContactId() const
{
    const auto rows = m_table->selectionModel()->selectedRows();
    if (rows.isEmpty()) return -1;
    return m_table->item(rows.first().row(), 0)->data(Qt::UserRole).toInt();
}

// ─── Slots ───────────────────────────────────────────────────────────────────

void MainWindow::onAdd()
{
    ContactDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        if (!m_db.addContact(dlg.contact())) {
            QMessageBox::critical(this, "Ошибка",
                "Не удалось добавить контакт:\n" + m_db.lastError());
        }
        refreshTable();
    }
}

void MainWindow::onEdit()
{
    const int id = selectedContactId();
    if (id < 0) return;

    Contact c = m_db.getContact(id);
    ContactDialog dlg(this, c);
    if (dlg.exec() == QDialog::Accepted) {
        if (!m_db.updateContact(dlg.contact())) {
            QMessageBox::critical(this, "Ошибка",
                "Не удалось обновить контакт:\n" + m_db.lastError());
        }
        refreshTable();
    }
}

void MainWindow::onDelete()
{
    const int id = selectedContactId();
    if (id < 0) return;

    const QString name = m_table->item(
        m_table->selectionModel()->selectedRows().first().row(), 0)->text();

    const auto btn = QMessageBox::question(
        this, "Подтверждение",
        QString("Удалить контакт «%1»?").arg(name),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);

    if (btn == QMessageBox::Yes) {
        if (!m_db.deleteContact(id)) {
            QMessageBox::critical(this, "Ошибка",
                "Не удалось удалить контакт:\n" + m_db.lastError());
        }
        refreshTable();
    }
}

void MainWindow::onSearch(const QString &)
{
    refreshTable();
}

void MainWindow::onSelectionChanged()
{
    const bool hasSelection = !m_table->selectionModel()->selectedRows().isEmpty();
    m_btnEdit->setEnabled(hasSelection);
    m_btnDelete->setEnabled(hasSelection);
}
