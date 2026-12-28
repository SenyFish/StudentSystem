#ifndef STUDENTCARDS_H
#define STUDENTCARDS_H

#include "student.h"

#include <QVector>

class QWidget;

QWidget *createStudentCards(const QVector<Student> &students, bool personalView, QWidget *parent);

#endif // STUDENTCARDS_H
