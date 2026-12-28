#include "student.h"

#include <QRegularExpression>

bool Student::isValidId(const QString &id)
{
    static const QRegularExpression pattern(QStringLiteral(R"(\A[0-9]{7}\z)"));
    return pattern.match(id).hasMatch();
}

QString Student::validationError() const
{
    if (!isValidId(id)) {
        return "学号必须是 7 位数字";
    }
    if (!isValidAge(age)) {
        return "年龄应在 15 至 100 岁之间";
    }
    if (name.trimmed().isEmpty() || gender.trimmed().isEmpty() || major.trimmed().isEmpty()) {
        return "姓名、性别和专业不能为空";
    }
    // 名册使用简单的五列 CSV，录入和导入时就要保证每条记录均可导出。
    static const QRegularExpression delimiter(QStringLiteral(R"([,\r\n])"));
    if (name.contains(delimiter) || gender.contains(delimiter) || major.contains(delimiter)) {
        return "姓名、性别和专业不能包含英文逗号或换行";
    }
    return {};
}

Student::Student()
    : age(0)
{
}

Student::Student(const QString &id, const QString &name, const QString &gender,
                 int age, const QString &major)
    : id(id), name(name), gender(gender), age(age), major(major)
{
}

