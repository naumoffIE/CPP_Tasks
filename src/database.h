#pragma once

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>
#include <QList>
#include <QDebug>

struct Contact {
    int    id;
    QString name;
    QString phone;
    QString email;
    QString address;
    QString notes;
};

class Database {
public:
    explicit Database(const QString &dbPath = "phonebook.db");
    ~Database();

    bool open();
    void close();

    bool        addContact(const Contact &c);
    bool        updateContact(const Contact &c);
    bool        deleteContact(int id);
    Contact     getContact(int id);
    QList<Contact> getAllContacts();
    QList<Contact> searchContacts(const QString &query);

    QString lastError() const { return m_lastError; }

private:
    bool createTable();

    QSqlDatabase m_db;
    QString      m_dbPath;
    QString      m_lastError;
};
