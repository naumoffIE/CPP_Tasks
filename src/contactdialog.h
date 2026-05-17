#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QDialogButtonBox>
#include "database.h"

// Диалог добавления / редактирования контакта
class ContactDialog : public QDialog {
    Q_OBJECT

public:
    explicit ContactDialog(QWidget *parent = nullptr, const Contact &c = {});

    Contact contact() const;

private:
    void setupUi();
    void populate(const Contact &c);

    QLineEdit *m_name;
    QLineEdit *m_phone;
    QLineEdit *m_email;
    QLineEdit *m_address;
    QTextEdit *m_notes;

    int m_id = 0;
};
