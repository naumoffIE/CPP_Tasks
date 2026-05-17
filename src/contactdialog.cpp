#include "contactdialog.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QRegularExpression>
#include <QRegularExpressionValidator>

ContactDialog::ContactDialog(QWidget *parent, const Contact &c)
    : QDialog(parent)
{
    setupUi();
    if (c.id != 0) {
        setWindowTitle("Редактировать контакт");
        populate(c);
    } else {
        setWindowTitle("Новый контакт");
    }
}

void ContactDialog::setupUi()
{
    setMinimumWidth(400);

    auto *formLayout = new QFormLayout;
    formLayout->setSpacing(10);
    formLayout->setContentsMargins(16, 16, 16, 8);

    m_name    = new QLineEdit(this);
    m_phone   = new QLineEdit(this);
    m_email   = new QLineEdit(this);
    m_address = new QLineEdit(this);
    m_notes   = new QTextEdit(this);
    m_notes->setFixedHeight(80);
    m_notes->setPlaceholderText("Дополнительная информация...");

    m_name->setPlaceholderText("Иван Петров");
    m_phone->setPlaceholderText("+7 (000) 000-00-00");
    m_email->setPlaceholderText("example@mail.ru");
    m_address->setPlaceholderText("г. Москва, ул. Примерная, д. 1");

    formLayout->addRow("Имя *",    m_name);
    formLayout->addRow("Телефон *", m_phone);
    formLayout->addRow("E-mail",   m_email);
    formLayout->addRow("Адрес",    m_address);
    formLayout->addRow("Заметки",  m_notes);

    auto *buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    buttons->button(QDialogButtonBox::Ok)->setText("Сохранить");
    buttons->button(QDialogButtonBox::Cancel)->setText("Отмена");

    connect(buttons, &QDialogButtonBox::accepted, this, [this] {
        if (m_name->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Поле «Имя» обязательно для заполнения.");
            m_name->setFocus();
            return;
        }
        if (m_phone->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Поле «Телефон» обязательно для заполнения.");
            m_phone->setFocus();
            return;
        }
        accept();
    });
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    auto *root = new QVBoxLayout(this);
    root->addLayout(formLayout);
    root->addWidget(buttons);
}

void ContactDialog::populate(const Contact &c)
{
    m_id = c.id;
    m_name->setText(c.name);
    m_phone->setText(c.phone);
    m_email->setText(c.email);
    m_address->setText(c.address);
    m_notes->setPlainText(c.notes);
}

Contact ContactDialog::contact() const
{
    return {
        m_id,
        m_name->text().trimmed(),
        m_phone->text().trimmed(),
        m_email->text().trimmed(),
        m_address->text().trimmed(),
        m_notes->toPlainText().trimmed()
    };
}
