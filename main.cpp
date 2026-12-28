#include "loginwindow.h"
#include "mainwindow.h"
#include "studentroster.h"

#include "ElaApplication.h"
#include <QApplication>
#include <QIcon>
#include <memory>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setWindowIcon(QIcon(":/icon.ico"));
    ElaApplication::getInstance()->init();
#ifdef Q_OS_WIN
    ElaApplication::getInstance()->setWindowDisplayMode(ElaApplicationType::Acrylic);
#endif

    StudentRoster roster;
    LoginWindow login(roster);
    std::unique_ptr<MainWindow> mainWindow;
    QObject::connect(&login, &LoginWindow::loginSuccess, &app, [&](const User &user) {
        mainWindow = std::make_unique<MainWindow>(roster, user);
        mainWindow->show();
        login.close();
    });

    login.show();
    return app.exec();
}
