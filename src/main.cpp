#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QFont>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("PhoneBook");
    app.setApplicationDisplayName("Телефонная книга");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("MyOrg");

    // Устанавливаем шрифт
    QFont font = app.font();
    font.setPointSize(11);
    app.setFont(font);

    MainWindow w;
    w.show();

    return app.exec();
}
