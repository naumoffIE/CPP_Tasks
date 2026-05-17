#include "database.h"
#include <QSqlRecord>

Database::Database(const QString &dbPath)
    : m_dbPath(dbPath)
{
}

Database::~Database()
{
    close();
}

bool Database::open()
{
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(m_dbPath);

    if (!m_db.open()) {
        m_lastError = m_db.lastError().text();
        qCritical() << "Cannot open database:" << m_lastError;
        return false;
    }

    return createTable();
}

void Database::close()
{
    if (m_db.isOpen()) {
        m_db.close();
    }
}

bool Database::createTable()
{
    QSqlQuery q(m_db);
    const QString sql = R"(
        CREATE TABLE IF NOT EXISTS contacts (
            id      INTEGER PRIMARY KEY AUTOINCREMENT,
            name    TEXT    NOT NULL,
            phone   TEXT    NOT NULL,
            email   TEXT,
            address TEXT,
            notes   TEXT
        )
    )";

    if (!q.exec(sql)) {
        m_lastError = q.lastError().text();
        qCritical() << "Cannot create table:" << m_lastError;
        return false;
    }
    return true;
}

bool Database::addContact(const Contact &c)
{
    QSqlQuery q(m_db);
    q.prepare(R"(
        INSERT INTO contacts (name, phone, email, address, notes)
        VALUES (:name, :phone, :email, :address, :notes)
    )");
    q.bindValue(":name",    c.name);
    q.bindValue(":phone",   c.phone);
    q.bindValue(":email",   c.email);
    q.bindValue(":address", c.address);
    q.bindValue(":notes",   c.notes);

    if (!q.exec()) {
        m_lastError = q.lastError().text();
        return false;
    }
    return true;
}

bool Database::updateContact(const Contact &c)
{
    QSqlQuery q(m_db);
    q.prepare(R"(
        UPDATE contacts
        SET name=:name, phone=:phone, email=:email,
            address=:address, notes=:notes
        WHERE id=:id
    )");
    q.bindValue(":id",      c.id);
    q.bindValue(":name",    c.name);
    q.bindValue(":phone",   c.phone);
    q.bindValue(":email",   c.email);
    q.bindValue(":address", c.address);
    q.bindValue(":notes",   c.notes);

    if (!q.exec()) {
        m_lastError = q.lastError().text();
        return false;
    }
    return true;
}

bool Database::deleteContact(int id)
{
    QSqlQuery q(m_db);
    q.prepare("DELETE FROM contacts WHERE id = :id");
    q.bindValue(":id", id);

    if (!q.exec()) {
        m_lastError = q.lastError().text();
        return false;
    }
    return true;
}

Contact Database::getContact(int id)
{
    Contact c{};
    QSqlQuery q(m_db);
    q.prepare("SELECT * FROM contacts WHERE id = :id");
    q.bindValue(":id", id);

    if (q.exec() && q.next()) {
        c.id      = q.value("id").toInt();
        c.name    = q.value("name").toString();
        c.phone   = q.value("phone").toString();
        c.email   = q.value("email").toString();
        c.address = q.value("address").toString();
        c.notes   = q.value("notes").toString();
    }
    return c;
}

QList<Contact> Database::getAllContacts()
{
    QList<Contact> list;
    QSqlQuery q("SELECT * FROM contacts ORDER BY name COLLATE NOCASE", m_db);

    while (q.next()) {
        Contact c;
        c.id      = q.value("id").toInt();
        c.name    = q.value("name").toString();
        c.phone   = q.value("phone").toString();
        c.email   = q.value("email").toString();
        c.address = q.value("address").toString();
        c.notes   = q.value("notes").toString();
        list.append(c);
    }
    return list;
}

QList<Contact> Database::searchContacts(const QString &query)
{
    QList<Contact> list;
    QSqlQuery q(m_db);
    q.prepare(R"(
        SELECT * FROM contacts
        WHERE name    LIKE :q
           OR phone   LIKE :q
           OR email   LIKE :q
           OR address LIKE :q
        ORDER BY name COLLATE NOCASE
    )");
    const QString pattern = "%" + query + "%";
    q.bindValue(":q", pattern);

    if (q.exec()) {
        while (q.next()) {
            Contact c;
            c.id      = q.value("id").toInt();
            c.name    = q.value("name").toString();
            c.phone   = q.value("phone").toString();
            c.email   = q.value("email").toString();
            c.address = q.value("address").toString();
            c.notes   = q.value("notes").toString();
            list.append(c);
        }
    }
    return list;
}
