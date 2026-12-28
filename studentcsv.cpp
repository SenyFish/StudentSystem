#include "studentcsv.h"

#include <QByteArray>
#include <QFile>
#include <QSaveFile>
#include <QSet>
#include <QStringConverter>
#include <QTextStream>
#include <utility>

namespace StudentCsv {
namespace {
const QStringList header = {"学号", "姓名", "性别", "年龄", "专业"};
}

ImportResult read(const QString &path, QVector<Student> &students)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return {0, 0, {}, file.errorString()};
    }

    QSet<QString> ids;
    for (const Student &student : std::as_const(students)) {
        ids.insert(student.getId());
    }

    ImportResult result;
    QVector<Student> additions;
    bool firstRow = true;
    int lineNumber = 0;
    while (!file.atEnd()) {
        const QByteArray bytes = file.readLine();
        ++lineNumber;
        if (file.error() != QFileDevice::NoError) {
            return {0, 0, {}, file.errorString()};
        }
        if (!bytes.isValidUtf8()) {
            return {0, 0, {}, QString("第 %1 行不是有效的 UTF-8 文本").arg(lineNumber)};
        }

        const QString line = QString::fromUtf8(bytes).trimmed();
        if (line.isEmpty()) {
            continue;
        }
        QStringList fields = line.split(',');
        for (QString &field : fields) {
            field = field.trimmed();
        }
        if (firstRow) {
            firstRow = false;
            if (fields == header) {
                continue;
            }
        }

        if (fields.size() != header.size()) {
            result.errors << QString("第 %1 行应有 5 列，实际有 %2 列").arg(lineNumber).arg(fields.size());
            continue;
        }
        const QString &id = fields.at(0);
        if (ids.contains(id)) {
            ++result.skipped;
            continue;
        }
        const Student student(id, fields.at(1), fields.at(2), fields.at(3).toInt(), fields.at(4));
        if (const auto error = student.validationError(); !error.isEmpty()) {
            result.errors << QString("第 %1 行：%2").arg(lineNumber).arg(error);
            continue;
        }

        additions.append(student);
        ids.insert(id);
    }

    if (additions.isEmpty() && result.skipped == 0 && result.errors.isEmpty()) {
        result.fileError = "文件中没有学生记录";
        return result;
    }
    result.added = static_cast<int>(additions.size());
    students.append(std::move(additions));
    return result;
}

QString write(const QString &path, const QVector<Student> &students)
{
    if (students.isEmpty()) {
        return "没有学生数据可导出";
    }
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return file.errorString();
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out.setGenerateByteOrderMark(true);
    out << header.join(',') << '\n';
    for (const Student &student : students) {
        if (const auto error = student.validationError(); !error.isEmpty()) {
            return QString("学号 %1 无法导出：%2").arg(student.getId(), error);
        }
        const QStringList fields = {
            student.getId(), student.getName(), student.getGender(),
            QString::number(student.getAge()), student.getMajor()
        };
        out << fields.join(',') << '\n';
    }
    out.flush();
    if (out.status() != QTextStream::Ok || !file.commit()) {
        return file.errorString();
    }
    return {};
}

} // namespace StudentCsv
