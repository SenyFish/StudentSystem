#ifndef STUDENTCSV_H
#define STUDENTCSV_H

#include "student.h"

#include <QStringList>
#include <QVector>

namespace StudentCsv {

struct ImportResult {
    int added = 0;
    int skipped = 0;
    QStringList errors;
    QString fileError;
};

// 行错误只影响该行，文件错误则保留原名册。
ImportResult read(const QString &path, QVector<Student> &students);
QString write(const QString &path, const QVector<Student> &students);

} // namespace StudentCsv

#endif // STUDENTCSV_H
