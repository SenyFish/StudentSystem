#include "mainwindow.h"

#include "studentcards.h"
#include "studenteditor.h"
#include "studentroster.h"

#include "ElaStatusBar.h"
#include "ElaTheme.h"

MainWindow::MainWindow(StudentRoster &roster, const User &user, QWidget *parent)
    : ElaWindow(parent)
{
    resize(1400, 800);
    setUserInfoCardVisible(false);
    setIsNavigationBarEnable(false);
    setWindowButtonFlag(ElaAppBarType::RouteBackButtonHint, false);
    setWindowButtonFlag(ElaAppBarType::RouteForwardButtonHint, false);
    auto *status = new ElaStatusBar(this);
    setStatusBar(status);
    const auto styleStatus = [status](ElaThemeType::ThemeMode mode) {
        status->setStyleSheet(QString("#ElaStatusBar { color: %1; background-color: %2; }")
                                  .arg(ElaThemeColor(mode, BasicText).name(), ElaThemeColor(mode, WindowBase).name()));
    };
    styleStatus(eTheme->getThemeMode());
    connect(eTheme, &ElaTheme::themeModeChanged, status, styleStatus);

    QString title = QString("学生信息管理系统 - %1（%2）").arg(user.getRealName(), user.getRoleString());
    QString message;
    QWidget *page;
    if (user.getRole() == UserRole::Admin) {
        auto *editor = new StudentEditor(roster, user.getUsername(), this);
        connect(editor, &StudentEditor::statusMessage, status, [status](const QString &text) {
            status->showMessage(text);
        });
        page = editor;
        message = QString("系统已加载 %1 条学生记录").arg(roster.students().size());
    } else {
        const bool personalView = user.getRole() == UserRole::Student;
        const auto visible = roster.visibleTo(user);
        page = createStudentCards(visible, personalView, this);
        if (personalView) {
            title += " - 学号：" + user.getStudentId();
            message = "您只能查看自己的学生信息";
        } else {
            title += " - 专业：" + user.getMajor();
            message = QString("您可以查看%1专业的 %2 名学生").arg(user.getMajor()).arg(visible.size());
        }
    }

    setWindowTitle(title);
    addPageNode("学生信息", page, ElaIconType::House);
    status->showMessage(message);
}
