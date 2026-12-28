#include "studentcsv.h"
#include "studentroster.h"
#include "usermanager.h"

#include <QFile>
#include <QSet>
#include <QTemporaryDir>
#include <QTest>

class RosterTest : public QObject
{
    Q_OBJECT

private slots:
    void roleViews()
    {
        const StudentRoster roster;
        const User admin("admin", {}, UserRole::Admin);
        const User teacher("teacher", {}, UserRole::Teacher, {}, {}, "计算机科学");
        const User student("student", {}, UserRole::Student, {}, "2021001");

        QCOMPARE(roster.students().size(), 35);
        QCOMPARE(roster.visibleTo(admin).size(), 35);
        const auto course = roster.visibleTo(teacher);
        QCOMPARE(course.size(), 4);
        for (const auto &row : course)
            QCOMPARE(row.getMajor(), teacher.getMajor());

        const auto personal = roster.visibleTo(student);
        QCOMPARE(personal.size(), 1);
        QCOMPARE(personal.first().getId(), student.getStudentId());
        QVERIFY(roster.visibleTo(User("unassigned", {}, UserRole::Teacher)).isEmpty());
        QVERIFY(roster.visibleTo(User("unknown", {}, UserRole::Student)).isEmpty());
    }

    void studentLogin()
    {
        const StudentRoster roster;
        auto &users = UserManager::getInstance();
        User user;
        const QString id = "2021001";
        const auto initialCount = users.getAllUsers().size();
        QVERIFY(!users.authenticate("9999999", {}, roster, user));
        QVERIFY(!users.authenticate(id, "wrong", roster, user));
        QCOMPARE(users.getAllUsers().size(), initialCount);
        QVERIFY(users.authenticate(id, {}, roster, user));
        QCOMPARE(user.getRole(), UserRole::Student);
        QCOMPARE(user.getStudentId(), id);
        QCOMPARE(user.getRealName(), QString("张三"));
        QVERIFY(!users.authenticate(id, "wrong", roster, user));
        QVERIFY(users.authenticate(id, id, roster, user));
        QCOMPARE(users.getAllUsers().size(), initialCount + 1);
        users.logout();
    }

    void editById()
    {
        StudentRoster roster;
        Student row("9000101", "林星禾", "女", 19, "软件工程");
        QVERIFY(roster.save(row).isEmpty());
        QVERIFY(!roster.save(row).isEmpty());
        row.setId("2021001");
        QVERIFY(!roster.save(row, "9000101").isEmpty());
        QCOMPARE(roster.students().size(), 36);
        row.setId("9000102");
        QVERIFY(roster.save(row, "9000101").isEmpty());
        QVERIFY(!roster.find("9000101"));

        const QSet<QString> ids{"9000102", "2021001"};
        QCOMPARE(roster.changeMajor(ids, "自动化"), 2);
        for (const auto &id : ids) {
            const auto *found = roster.find(id);
            QVERIFY(found);
            QCOMPARE(found->getMajor(), QString("自动化"));
        }
        QCOMPARE(roster.remove(ids), 2);
        QCOMPARE(roster.students().size(), 34);
        QVERIFY(!roster.find("9000102"));
        QVERIFY(!roster.find("2021001"));
    }

    void csvRoundTrip()
    {
        QTemporaryDir dir("roster-XXXXXX");
        QVERIFY2(dir.isValid(), qPrintable(dir.errorString()));
        QFile file(dir.filePath("名册.csv"));
        const StudentRoster roster;
        const auto error = StudentCsv::write(file.fileName(), roster.students());
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QVERIFY(file.open(QIODevice::ReadOnly));
        QCOMPARE(file.read(3), QByteArray::fromHex("efbbbf"));
        file.close();

        QVector<Student> rows;
        const auto result = StudentCsv::read(file.fileName(), rows);
        QVERIFY2(result.fileError.isEmpty(), qPrintable(result.fileError));
        QVERIFY(result.errors.isEmpty());
        QCOMPARE(result.added, 35);
        QCOMPARE(rows.size(), roster.students().size());
        for (int i = 0; i < rows.size(); ++i) {
            const auto &source = roster.students().at(i);
            QCOMPARE(rows.at(i).getId(), source.getId());
            QCOMPARE(rows.at(i).getName(), source.getName());
            QCOMPARE(rows.at(i).getGender(), source.getGender());
            QCOMPARE(rows.at(i).getAge(), source.getAge());
            QCOMPARE(rows.at(i).getMajor(), source.getMajor());
        }
    }

    void invalidEditsPreserveRoster()
    {
        StudentRoster roster;
        const Student invalid("9000103", "含,逗号", "女", 19, "软件工程");
        QVERIFY(!roster.save(invalid).isEmpty());
        QVERIFY(!roster.save(invalid, "2021001").isEmpty());
        QCOMPARE(roster.students().size(), 35);
        QCOMPARE(roster.find("2021001")->getName(), QString("张三"));
        QVERIFY(!roster.find("9000103"));
    }

    void csvMixedRows()
    {
        QTemporaryDir dir("roster-XXXXXX");
        QVERIFY2(dir.isValid(), qPrintable(dir.errorString()));
        QFile file(dir.filePath("import.csv"));
        const QByteArray data = "2021001,已存在,男,19,软件工程\n"
                                "9000101,林星禾,女,19,软件工程\n"
                                "9000101,文件内重复,男,20,数据科学\n"
                                "9000102,年龄错误,女,14,软件工程\n"
                                "900010X,学号错误,男,20,数据科学\n"
                                "9000103,缺列\n"
                                "9000104,含\r回车,女,19,软件工程\n";
        QVERIFY(file.open(QIODevice::WriteOnly));
        QCOMPARE(file.write(data), data.size());
        file.close();

        StudentRoster roster;
        auto rows = roster.students();
        const auto result = StudentCsv::read(file.fileName(), rows);
        QVERIFY2(result.fileError.isEmpty(), qPrintable(result.fileError));
        QCOMPARE(result.added, 1);
        QCOMPARE(result.skipped, 2);
        QCOMPARE(result.errors.size(), 4);
        QCOMPARE(rows.size(), 36);
        QCOMPARE(rows.last().getName(), QString("林星禾"));
    }

    void csvFileErrorsPreserveData()
    {
        QTemporaryDir dir("roster-XXXXXX");
        QVERIFY2(dir.isValid(), qPrintable(dir.errorString()));
        QFile file(dir.filePath("preserve.csv"));
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.close();
        QVector<Student> rows{Student("9000101", "林星禾", "女", 19, "软件工程")};
        QVERIFY(!StudentCsv::read(file.fileName(), rows).fileError.isEmpty());
        QCOMPARE(rows.size(), 1);

        const QByteArray original = "9000102,江小舟,男,20,数据科学\n";
        const QByteArray invalid = original + "\xFF";
        QVERIFY(file.open(QIODevice::WriteOnly));
        QCOMPARE(file.write(invalid), invalid.size());
        file.close();
        QVERIFY(!StudentCsv::read(file.fileName(), rows).fileError.isEmpty());
        QCOMPARE(rows.size(), 1);

        QVERIFY(file.open(QIODevice::WriteOnly));
        QCOMPARE(file.write(original), original.size());
        file.close();
        rows.append(Student("9000103", "含,逗号", "男", 20, "数据科学"));
        QVERIFY(!StudentCsv::write(file.fileName(), rows).isEmpty());
        QVERIFY(file.open(QIODevice::ReadOnly));
        QCOMPARE(file.readAll(), original);
    }
};

QTEST_GUILESS_MAIN(RosterTest)
#include "tst_roster.moc"
