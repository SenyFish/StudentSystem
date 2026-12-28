#include "studentcards.h"

#include "ElaScrollArea.h"
#include "ElaText.h"
#include "ModernAvatar.h"
#include "flatcardwidget.h"

#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <algorithm>

namespace {
constexpr int spacing = 25;

ElaText *label(QWidget *parent, const QString &text, int pixels, const QString &style = {})
{
    auto *result = new ElaText(parent);
    result->setTextFormat(Qt::PlainText);
    result->setWordWrap(false);
    result->setTextPixelSize(pixels);
    if (!style.isEmpty()) {
        result->setStyleSheet("background-color: transparent; " + style);
    }
    result->setText(text);
    return result;
}

QHBoxLayout *identity(QWidget *parent, const Student &student, bool personal)
{
    auto *avatar = new ModernAvatar(parent);
    avatar->setGender(student.getGender());
    if (!personal) {
        avatar->setFixedSize(80, 80);
    }

    auto *details = new QVBoxLayout;
    details->setSpacing(personal ? 10 : 5);
    details->setAlignment(Qt::AlignVCenter);
    details->addWidget(label(parent, student.getName(), personal ? 36 : 18,
                             personal ? "font-weight: bold; color: #667eea;" : "font-weight: bold;"));
    details->addWidget(label(parent, QString("学号：%1").arg(student.getId()),
                             personal ? 18 : 13, "color: #888;"));
    if (!personal) {
        const auto summary = QString("%1 | %2 | %3岁")
                                 .arg(student.getMajor(), student.getGender(), QString::number(student.getAge()));
        details->addWidget(label(parent, summary, 13));
    }

    auto *row = new QHBoxLayout;
    row->setSpacing(personal ? 30 : 15);
    row->addWidget(avatar);
    row->addLayout(details);
    row->addStretch();
    return row;
}

QWidget *infoBlock(QWidget *parent, const QString &title, const QString &value, const QString &color)
{
    auto *block = new FlatCardWidget(parent);
    block->setElevation(1);
    block->setMinimumHeight(100);
    auto *layout = new QVBoxLayout(block);
    layout->setContentsMargins(20, 15, 20, 15);
    layout->setSpacing(8);
    layout->addWidget(label(block, title, 14, QString("color: %1; font-weight: bold;").arg(color)));
    layout->addWidget(label(block, value, 20, "font-weight: bold;"));
    return block;
}

QWidget *personalCard(QWidget *parent, const Student &student)
{
    auto *card = new FlatCardWidget(parent);
    card->setElevation(3);
    card->setMinimumHeight(500);
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(50, 40, 50, 40);
    layout->setSpacing(30);
    layout->addLayout(identity(card, student, true));

    auto *separator = new QWidget(card);
    separator->setFixedHeight(1);
    separator->setStyleSheet("background-color: #E0E0E0;");
    layout->addWidget(separator);

    auto *info = new QGridLayout;
    info->setSpacing(spacing);
    info->setContentsMargins(0, 20, 0, 20);
    info->addWidget(infoBlock(card, "性别", student.getGender(), "#f093fb"), 0, 0);
    info->addWidget(infoBlock(card, "年龄", QString("%1岁").arg(student.getAge()), "#4facfe"), 0, 1);
    info->addWidget(infoBlock(card, "专业", student.getMajor(), "#43e97b"), 0, 2, 1, 2);
    layout->addLayout(info);
    layout->addStretch();
    return card;
}

class StudentCardArea final : public ElaScrollArea
{
public:
    StudentCardArea(const QVector<Student> &students, bool personalView, QWidget *parent)
        : ElaScrollArea(parent)
    {
        setWidgetResizable(true);
        setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

        auto *container = new QWidget;
        grid = new QGridLayout(container);
        grid->setSizeConstraint(QLayout::SetMinimumSize);
        grid->setSpacing(spacing);
        grid->setContentsMargins(spacing, spacing, spacing, spacing);
        grid->setAlignment(Qt::AlignTop | Qt::AlignHCenter);

        if (students.isEmpty()) {
            grid->addWidget(label(container, "暂无学生信息", 18, "color: #95A5A6;"), 0, 0);
        } else if (personalView) {
            grid->addWidget(personalCard(container, students.first()), 0, 0);
        } else {
            for (const auto &student : students) {
                auto *card = new FlatCardWidget(container);
                card->setElevation(1);
                auto *row = identity(card, student, false);
                row->setContentsMargins(15, 15, 15, 15);
                card->setLayout(row);
                card->setMinimumSize(card->sizeHint().expandedTo(QSize(320, 130)));
                cardWidth = (std::max)(cardWidth, card->minimumWidth());
                cards.append(card);
            }
            arrangeCards();
        }
        setWidget(container);
    }

protected:
    void resizeEvent(QResizeEvent *event) override
    {
        ElaScrollArea::resizeEvent(event);
        arrangeCards();
    }

private:
    void arrangeCards()
    {
        if (cards.isEmpty()) {
            return;
        }
        const int available = viewport()->width() - 2 * spacing;
        const int count = std::clamp((available + spacing) / (cardWidth + spacing), 1, 3);
        if (columns == count) {
            return;
        }
        columns = count;
        for (int i = 0; i < cards.size(); ++i) {
            grid->removeWidget(cards[i]);
            grid->addWidget(cards[i], i / columns, i % columns);
        }
    }

    QGridLayout *grid;
    QVector<QWidget *> cards;
    int cardWidth = 0;
    int columns = 0;
};
} // namespace

QWidget *createStudentCards(const QVector<Student> &students, bool personalView, QWidget *parent)
{
    return new StudentCardArea(students, personalView, parent);
}
