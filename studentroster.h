#pragma once

#include "studentcsv.h"
#include "user.h"

#include <QSet>

class StudentRoster
{
public:
    StudentRoster();
    static const QStringList &majors();
    const QVector<Student> &students() const { return m_students; }
    QVector<Student> visibleTo(const User &user) const;
    const Student *find(const QString &id) const;

    // originalId 为空表示新增。修改学号时仍按原学号定位学生。
    QString save(const Student &student, const QString &originalId = {});
    int remove(const QSet<QString> &ids);
    int changeMajor(const QSet<QString> &ids, const QString &major);
    void sortById();
    StudentCsv::ImportResult importCsv(const QString &path);

private:
    QVector<Student> m_students;
};
