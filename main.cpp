#include "mainwindow.h"
#include "loginwindow.h"
#include "usermanager.h"
#include "ElaApplication.h"

#include <QApplication>
#include <QDebug>
#include <QIcon>

int main(int argc, char *argv[])
{
    qDebug() << "程序启动";

    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);

    QApplication a(argc, argv);
    a.setWindowIcon(QIcon(":/icon.ico"));
    a.setQuitOnLastWindowClosed(false);

    qDebug() << "QApplication 创建成功";

    ElaApplication::getInstance()->init();

#ifdef Q_OS_WIN
    ElaApplication::getInstance()->setWindowDisplayMode(ElaApplicationType::Acrylic);
#endif

    MainWindow *mainWindow = new MainWindow();
    mainWindow->setWindowTitle("学生信息管理系统");

    LoginWindow *loginWindow = new LoginWindow();
    loginWindow->setWindowTitle("学生信息管理系统 - 登录");
    loginWindow->resize(1200, 800);
    loginWindow->setMainWindow(mainWindow);

    QObject::connect(loginWindow, &LoginWindow::loginSuccess,
                     [mainWindow, loginWindow, &a](const QString &) {
        const User user = UserManager::getInstance().getCurrentUser();
        const UserRole userRole = user.getRole();
        const QString realName = user.getRealName();
        const QString roleString = user.getRoleString();
        const QString studentId = user.getStudentId();
        const QString major = user.getMajor();

        if (mainWindow) {
            QString title = QString("学生信息管理系统 - %1（%2）").arg(realName, roleString);
            if (userRole == UserRole::Student && !studentId.isEmpty()) {
                title += QString(" - 学号：%1").arg(studentId);
            } else if (userRole == UserRole::Teacher && !major.isEmpty()) {
                title += QString(" - 专业：%1").arg(major);
            }
            mainWindow->setWindowTitle(title);
            mainWindow->showForUser(userRole, studentId, major);
        }

        if (loginWindow) {
            loginWindow->hide();
            loginWindow->deleteLater();
        }

        a.setQuitOnLastWindowClosed(true);
    });

    loginWindow->show();
    return a.exec();
}
