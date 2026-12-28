#include "loginwindow.h"
#include "mainwindow.h"
#include "ModernAvatar.h"
#include "operationlog.h"
#include "studenteditor.h"
#include "studentroster.h"

#include "ElaApplication.h"
#include "ElaComboBox.h"
#include "ElaDialog.h"
#include "ElaLineEdit.h"
#include "ElaPushButton.h"
#include "ElaTableView.h"
#include <QApplication>
#include <QPointer>
#include <QSignalSpy>
#include <QStatusBar>
#include <QTest>

namespace {
bool click(QWidget &parent, const QString &text)
{
    const auto buttons = parent.findChildren<ElaPushButton *>();
    for (auto *button : buttons) {
        if (button->isVisible() && button->isEnabled() && button->text() == text) {
            button->click();
            return true;
        }
    }
    return false;
}

ElaLineEdit *input(QWidget &parent, const QString &hint)
{
    const auto fields = parent.findChildren<ElaLineEdit *>();
    for (auto *field : fields) {
        if (field->isVisible() && field->placeholderText().contains(hint)) {
            return field;
        }
    }
    return nullptr;
}

void showWindow(QWidget &window)
{
    window.setAttribute(Qt::WA_DontShowOnScreen);
    window.show();
}
} // namespace

class WindowsTest : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase()
    {
        ElaApplication::getInstance()->init();
        QVERIFY(qApp->quitOnLastWindowClosed());
    }

    void loginAndAccountInfo()
    {
        const StudentRoster roster;
        LoginWindow login(roster);
        showWindow(login);
        QVERIFY(click(login, "账号说明"));
        QPointer<ElaDialog> dialog = login.findChild<ElaDialog *>();
        QVERIFY(dialog && dialog->isVisible());
        QCOMPARE(dialog->findChildren<ElaPushButton *>().size(), 1);
        QVERIFY(click(*dialog, "关闭"));
        QTRY_VERIFY(dialog.isNull());

        auto *account = input(login, "用户名");
        auto *password = input(login, "密码");
        QVERIFY(account && password);
        QSignalSpy success(&login, &LoginWindow::loginSuccess);
        account->setText("2021001");
        password->setText("wrong");
        QVERIFY(click(login, "登 录"));
        QCOMPARE(success.size(), 0);
        QVERIFY(password->text().isEmpty());
        QTest::keyClick(password, Qt::Key_Return);
        QCOMPARE(success.size(), 1);
        QCOMPARE(qvariant_cast<User>(success.first().first()).getStudentId(), QString("2021001"));
        QVERIFY(login.close());
    }

    void readOnlyViews()
    {
        StudentRoster roster;
        MainWindow teacher(roster, User("teacher", {}, UserRole::Teacher, {}, {}, "计算机科学"));
        showWindow(teacher);
        QCOMPARE(teacher.findChildren<ModernAvatar *>().size(), 4);
        QVERIFY(!teacher.findChild<StudentEditor *>());
        teacher.resize(760, 600);
        QCOMPARE(teacher.findChildren<ModernAvatar *>().size(), 4);

        MainWindow student(roster, User("student", {}, UserRole::Student, {}, "2021001"));
        showWindow(student);
        QCOMPARE(student.findChildren<ModernAvatar *>().size(), 1);
        QVERIFY(!student.findChild<StudentEditor *>());
        QVERIFY(!student.findChild<ElaTableView *>());
    }

    void adminActions()
    {
        StudentRoster roster;
        MainWindow admin(roster, User("admin", {}, UserRole::Admin));
        showWindow(admin);
        auto *editor = admin.findChild<StudentEditor *>();
        QVERIFY(editor && editor->isVisible());
        auto *table = editor->findChild<ElaTableView *>();
        QVERIFY(table);
        QCOMPARE(table->model()->rowCount(), 35);
        const auto selectRow = [table](int row) {
            const auto index = table->model()->index(row, 0);
            table->selectionModel()->select(index, QItemSelectionModel::Select | QItemSelectionModel::Rows);
        };

        auto *id = input(*editor, "学号");
        auto *name = input(*editor, "姓名");
        auto *search = input(*editor, "搜索");
        QVERIFY(id && name && search && id != search);
        id->setText("9000101");
        name->setText("林星禾");
        QVERIFY(click(*editor, "添加学生"));
        QCOMPARE(table->model()->rowCount(), 36);
        search->setText("星禾");
        QTest::keyClick(search, Qt::Key_Return);
        QCOMPARE(table->model()->rowCount(), 1);
        const auto first = table->model()->index(0, 0);
        QTest::mouseClick(table->viewport(), Qt::LeftButton, Qt::NoModifier,
                          table->visualRect(first).center());
        QCOMPARE(id->text(), QString("9000101"));
        id->setText("9000102");
        QVERIFY(click(*editor, "修改学生"));
        QVERIFY(roster.find("9000102"));
        QVERIFY(!roster.find("9000101"));

        QVERIFY(click(*editor, "删除学生"));
        QPointer<ElaDialog> dialog = editor->findChild<ElaDialog *>();
        QVERIFY(dialog && dialog->isVisible());
        QCOMPARE(dialog->findChildren<ElaPushButton *>().size(), 2);
        QVERIFY(click(*dialog, "取消"));
        QTRY_VERIFY(dialog.isNull());
        QCOMPARE(roster.students().size(), 36);
        QVERIFY(click(*editor, "删除学生"));
        dialog = editor->findChild<ElaDialog *>();
        QVERIFY(dialog && click(*dialog, "确定删除"));
        QTRY_VERIFY(dialog.isNull());
        QCOMPARE(roster.students().size(), 35);
        QVERIFY(!roster.find("9000102"));

        QVERIFY(click(*editor, "排序"));
        selectRow(0);
        selectRow(1);
        QVERIFY(click(*editor, "批量改专业"));
        dialog = editor->findChild<ElaDialog *>();
        QVERIFY(dialog);
        auto *major = dialog->findChild<ElaComboBox *>();
        QVERIFY(major);
        major->setCurrentText("自动化");
        QVERIFY(click(*dialog, "确定修改"));
        QTRY_VERIFY(dialog.isNull());
        QCOMPARE(roster.find("2021001")->getMajor(), QString("自动化"));
        QCOMPARE(roster.find("2021002")->getMajor(), QString("自动化"));

        selectRow(0);
        selectRow(1);
        QVERIFY(click(*editor, "批量删除"));
        dialog = editor->findChild<ElaDialog *>();
        QVERIFY(dialog && click(*dialog, "确定删除"));
        QTRY_VERIFY(dialog.isNull());
        QCOMPARE(table->model()->rowCount(), 33);
        QVERIFY(!roster.find("2021001") && !roster.find("2021002"));
        QCOMPARE(LogManager::getInstance().getLogsByUsername("admin").size(), 5);
    }

    void keyboardSelectionAndRefresh()
    {
        StudentRoster roster;
        MainWindow admin(roster, User("operator", {}, UserRole::Admin));
        showWindow(admin);
        auto *editor = admin.findChild<StudentEditor *>();
        QVERIFY(editor);
        auto *table = editor->findChild<ElaTableView *>();
        auto *name = input(*editor, "姓名");
        auto *search = input(*editor, "搜索");
        QVERIFY(table && name && search);

        const auto first = table->model()->index(0, 0);
        QTest::mouseClick(table->viewport(), Qt::LeftButton, Qt::NoModifier,
                          table->visualRect(first).center());
        QCOMPARE(name->text(), QString("张三"));
        QTest::keyClick(table, Qt::Key_Down);
        QCOMPARE(name->text(), QString("孙八"));
        name->setText("陈晓");
        QVERIFY(click(*editor, "修改学生"));
        QCOMPARE(roster.find("2021001")->getName(), QString("张三"));
        QCOMPARE(roster.find("2021006")->getName(), QString("陈晓"));

        search->setText("陈晓");
        QVERIFY(click(*editor, "搜索"));
        QCOMPARE(table->model()->rowCount(), 1);
        QVERIFY(admin.statusBar()->currentMessage().contains("1 条"));
        QVERIFY(click(*editor, "刷新"));
        QCOMPARE(table->model()->rowCount(), 35);
        QVERIFY(admin.statusBar()->currentMessage().contains("35 条"));
    }
};

QTEST_MAIN(WindowsTest)
#include "tst_windows.moc"
