#include "studenteditor.h"

#include "actiondialog.h"
#include "flatcardwidget.h"
#include "operationlog.h"
#include "studentroster.h"

#include "ElaComboBox.h"
#include "ElaLineEdit.h"
#include "ElaPushButton.h"
#include "ElaScrollArea.h"
#include "ElaSpinBox.h"
#include "ElaTableView.h"
#include "ElaText.h"
#include <QFileDialog>
#include <QFontInfo>
#include <QFormLayout>
#include <QGridLayout>
#include <QHeaderView>
#include <QPlainTextEdit>
#include <QStandardItemModel>
#include <QVBoxLayout>

namespace {
ElaText *heading(const QString &text, QWidget *parent)
{
    auto *label = new ElaText(text, 20, parent);
    label->setWordWrap(false);
    label->setStyleSheet("font-weight: bold; color: #667eea;");
    return label;
}

ElaPushButton *button(const QString &text, QWidget *parent, const QColor &color = {})
{
    auto *result = new ElaPushButton(text, parent);
    result->setMinimumWidth(78);
    result->setBorderRadius(8);
    if (color.isValid()) {
        result->setLightDefaultColor(color);
        result->setDarkDefaultColor(color);
        result->setLightHoverColor(color.lighter(110));
        result->setDarkHoverColor(color.lighter(110));
        result->setLightPressColor(color.darker(110));
        result->setDarkPressColor(color.darker(110));
        result->setLightTextColor(Qt::white);
        result->setDarkTextColor(Qt::white);
    }
    return result;
}

ElaComboBox *choiceBox(QWidget *parent, const QStringList &items)
{
    auto *combo = new ElaComboBox(parent);
    // Ela 用像素指定字体，Windows 的 Qt 样式按点数计算下拉框宽度。
    QFont font = combo->font();
    font.setPointSizeF(QFontInfo(font).pointSizeF());
    combo->setFont(font);
    combo->addItems(items);
    return combo;
}

// 从 CSV 导入的专业可能不在预设列表里，编辑时必须保留原值。
void selectValue(ElaComboBox *combo, const QString &value)
{
    if (combo->findText(value) < 0) {
        combo->addItem(value);
    }
    combo->setCurrentText(value);
}
} // namespace

StudentEditor::StudentEditor(StudentRoster &roster, const QString &username, QWidget *parent)
    : QWidget(parent), m_roster(roster), m_username(username)
{
    auto *layout = new QHBoxLayout(this);
    layout->setSpacing(16);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->addWidget(createForm(), 2);
    layout->addWidget(createTable(), 5);
    refreshTable();
}

QWidget *StudentEditor::createForm()
{
    auto *scroll = new ElaScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scroll->setMinimumWidth(340);
    scroll->setMaximumWidth(480);
    auto *panel = new FlatCardWidget(scroll);
    auto *layout = new QVBoxLayout(panel);
    layout->setSizeConstraint(QLayout::SetMinimumSize);
    layout->setContentsMargins(22, 24, 22, 24);
    layout->setSpacing(16);
    layout->addWidget(heading("学生信息录入", panel));

    m_id = new ElaLineEdit(panel);
    m_id->setPlaceholderText("请输入 7 位学号");
    m_name = new ElaLineEdit(panel);
    m_name->setPlaceholderText("请输入姓名");
    m_gender = choiceBox(panel, {"男", "女"});
    m_age = new ElaSpinBox(panel);
    m_age->setRange(15, 100);
    m_age->setValue(18);
    m_major = choiceBox(panel, StudentRoster::majors());

    auto *form = new QFormLayout;
    form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    form->setVerticalSpacing(14);
    form->setLabelAlignment(Qt::AlignVCenter);
    form->addRow(new ElaText("学号", 15, panel), m_id);
    form->addRow(new ElaText("姓名", 15, panel), m_name);
    form->addRow(new ElaText("性别", 15, panel), m_gender);
    form->addRow(new ElaText("年龄", 15, panel), m_age);
    form->addRow(new ElaText("专业", 15, panel), m_major);
    layout->addLayout(form);

    auto *add = button("添加学生", panel, QColor("#5866ca"));
    auto *edit = button("修改学生", panel, QColor("#137960"));
    auto *remove = button("删除学生", panel, QColor("#bd4054"));
    auto *clear = button("清空输入", panel);
    connect(add, &ElaPushButton::clicked, this, [this] { saveStudent(false); });
    connect(edit, &ElaPushButton::clicked, this, [this] { saveStudent(true); });
    connect(remove, &ElaPushButton::clicked, this, [this] { confirmDelete(false); });
    connect(clear, &ElaPushButton::clicked, this, &StudentEditor::clearForm);
    auto *actions = new QGridLayout;
    actions->addWidget(add, 0, 0);
    actions->addWidget(edit, 0, 1);
    actions->addWidget(remove, 1, 0);
    actions->addWidget(clear, 1, 1);
    layout->addLayout(actions);
    layout->addSpacing(8);
    layout->addWidget(heading("批量操作", panel));

    auto *removeSelected = button("批量删除", panel);
    auto *modifySelected = button("批量改专业", panel);
    connect(removeSelected, &ElaPushButton::clicked, this, [this] { confirmDelete(true); });
    connect(modifySelected, &ElaPushButton::clicked, this, &StudentEditor::changeMajor);
    layout->addWidget(removeSelected);
    layout->addWidget(modifySelected);
    layout->addStretch();
    scroll->setWidget(panel);
    return scroll;
}

QWidget *StudentEditor::createTable()
{
    auto *panel = new FlatCardWidget(this);
    auto *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(22, 24, 22, 24);
    layout->setSpacing(16);
    auto *header = new QHBoxLayout;
    header->addWidget(heading("学生信息列表", panel));
    header->addStretch();
    auto *importButton = button("导入", panel);
    auto *exportButton = button("导出", panel);
    connect(importButton, &ElaPushButton::clicked, this, &StudentEditor::importCsv);
    connect(exportButton, &ElaPushButton::clicked, this, &StudentEditor::exportCsv);
    header->addWidget(importButton);
    header->addWidget(exportButton);
    layout->addLayout(header);

    auto *tools = new QHBoxLayout;
    m_search = new ElaLineEdit(panel);
    m_search->setPlaceholderText("搜索学号或姓名");
    auto *query = button("搜索", panel, QColor("#5866ca"));
    auto *refresh = button("刷新", panel);
    auto *sort = button("排序", panel);
    connect(m_search, &ElaLineEdit::returnPressed, this, &StudentEditor::search);
    connect(query, &ElaPushButton::clicked, this, &StudentEditor::search);
    connect(refresh, &ElaPushButton::clicked, this, [this] { refreshTable(); });
    connect(sort, &ElaPushButton::clicked, this, [this] {
        m_roster.sortById();
        refreshTable();
    });
    tools->addWidget(m_search, 1);
    tools->addWidget(query);
    tools->addWidget(refresh);
    tools->addWidget(sort);
    layout->addLayout(tools);

    m_table = new ElaTableView(panel);
    m_model = new QStandardItemModel(m_table);
    m_model->setHorizontalHeaderLabels({"学号", "姓名", "性别", "年龄", "专业"});
    m_table->setModel(m_model);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->verticalHeader()->hide();
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->setColumnWidth(0, 100);
    m_table->setColumnWidth(1, 100);
    m_table->setColumnWidth(2, 60);
    m_table->setColumnWidth(3, 60);
    connect(m_table->selectionModel(), &QItemSelectionModel::selectionChanged, this, [this] {
        const auto selected = m_table->selectionModel()->selectedRows();
        if (selected.size() == 1) {
            loadStudent(selected.first().data().toString());
        }
    });
    layout->addWidget(m_table, 1);
    return panel;
}

void StudentEditor::refreshTable(const QString &keyword)
{
    if (keyword.isEmpty()) {
        m_search->clear();
    }
    m_model->removeRows(0, m_model->rowCount());
    for (const auto &row : m_roster.students()) {
        if (!row.getId().contains(keyword) && !row.getName().contains(keyword, Qt::CaseInsensitive)) {
            continue;
        }
        m_model->appendRow({new QStandardItem(row.getId()), new QStandardItem(row.getName()),
                            new QStandardItem(row.getGender()), new QStandardItem(QString::number(row.getAge())),
                            new QStandardItem(row.getMajor())});
    }
    emit statusMessage((keyword.isEmpty() ? QString("名册共 %1 条记录") : QString("找到 %1 条记录"))
                           .arg(m_model->rowCount()));
}

void StudentEditor::search()
{
    refreshTable(m_search->text().trimmed());
}

void StudentEditor::loadStudent(const QString &id)
{
    const auto *student = m_roster.find(id);
    if (!student) {
        emit statusMessage("选择失败 · 未找到该学号的学生");
        return;
    }
    m_editingId = id;
    m_id->setText(id);
    m_name->setText(student->getName());
    selectValue(m_gender, student->getGender());
    m_age->setValue(student->getAge());
    selectValue(m_major, student->getMajor());
}

void StudentEditor::clearForm()
{
    m_editingId.clear();
    m_id->clear();
    m_name->clear();
    m_gender->setCurrentIndex(0);
    m_age->setValue(18);
    m_major->setCurrentIndex(0);
    m_table->clearSelection();
}

void StudentEditor::saveStudent(bool editing)
{
    if (editing && m_editingId.isEmpty()) {
        emit statusMessage("修改失败 · 请先在表格中选择要修改的学生");
        return;
    }

    const auto id = m_id->text().trimmed();
    const auto name = m_name->text().trimmed();
    const Student row(id, name, m_gender->currentText(), m_age->value(), m_major->currentText());
    const auto error = m_roster.save(row, editing ? m_editingId : QString());
    if (!error.isEmpty()) {
        emit statusMessage("保存失败 · " + error);
        return;
    }

    const auto type = editing ? OperationType::Modify : OperationType::Add;
    const auto detail = QString("%1学生 %2（学号 %3）").arg(editing ? "修改" : "添加", name, id);
    LogManager::getInstance().addLog(type, m_username, detail);
    refreshTable();
    if (editing) {
        m_editingId = id;
    } else {
        clearForm();
    }
    emit statusMessage("保存成功 · " + detail);
}

QSet<QString> StudentEditor::selectedIds() const
{
    QSet<QString> ids;
    const auto rows = m_table->selectionModel()->selectedRows();
    for (const auto &row : rows) {
        ids.insert(row.data().toString());
    }
    return ids;
}

void StudentEditor::confirmDelete(bool batch)
{
    const auto ids = batch ? selectedIds() : QSet<QString>{m_id->text().trimmed()};
    QString target;
    if (batch) {
        if (ids.isEmpty()) {
            emit statusMessage("批量删除 · 请先选择要删除的学生");
            return;
        }
        target = QString("选中的 %1 条学生记录").arg(ids.size());
    } else {
        const auto *student = m_roster.find(*ids.cbegin());
        if (!student) {
            emit statusMessage("删除失败 · 请输入名册中已有的学号");
            return;
        }
        target = QString("学生 %1（学号 %2）").arg(student->getName(), student->getId());
    }

    auto *dialog = new ActionDialog(this, batch ? "批量删除确认" : "确认删除", "确定删除");
    auto *label = new ElaText(dialog);
    label->setTextFormat(Qt::PlainText);
    label->setTextPixelSize(16);
    label->setText(QString("确定要删除%1吗？").arg(target));
    label->setFixedWidth(400);
    dialog->body()->addWidget(label);
    connect(dialog, &QDialog::accepted, this, [this, ids, batch, target] {
        const int count = m_roster.remove(ids);
        const auto detail = QString("已删除 %1 条学生记录").arg(count);
        LogManager::getInstance().addLog(batch ? OperationType::BatchDelete : OperationType::Delete,
                                         m_username, "删除" + target);
        refreshTable();
        clearForm();
        emit statusMessage("删除成功 · " + detail);
    });
    dialog->open();
}

void StudentEditor::changeMajor()
{
    const auto ids = selectedIds();
    if (ids.isEmpty()) {
        emit statusMessage("批量修改 · 请先选择要修改的学生");
        return;
    }

    auto *dialog = new ActionDialog(this, "批量修改专业", "确定修改");
    auto *title = new ElaText(QString("为选中的 %1 名学生修改专业").arg(ids.size()), 16, dialog);
    title->setWordWrap(false);
    dialog->body()->addWidget(title);
    auto *major = choiceBox(dialog, StudentRoster::majors());
    dialog->body()->addWidget(major);
    connect(dialog, &QDialog::accepted, this, [this, ids, major] {
        const QString value = major->currentText();
        const int count = m_roster.changeMajor(ids, value);
        const auto detail = QString("已将 %1 名学生的专业改为%2").arg(count).arg(value);
        LogManager::getInstance().addLog(OperationType::BatchModify, m_username, detail);
        refreshTable();
        if (ids.contains(m_editingId)) {
            m_major->setCurrentText(value);
        }
        emit statusMessage("修改成功 · " + detail);
    });
    dialog->open();
}

void StudentEditor::exportCsv()
{
    const auto path = QFileDialog::getSaveFileName(this, "导出学生数据", "students.csv", "CSV 文件 (*.csv)");
    if (path.isEmpty()) {
        return;
    }
    const auto error = StudentCsv::write(path, m_roster.students());
    if (!error.isEmpty()) {
        emit statusMessage("导出失败 · " + error);
        return;
    }
    const auto detail = QString("已导出全部 %1 条学生记录").arg(m_roster.students().size());
    LogManager::getInstance().addLog(OperationType::Export, m_username, detail);
    emit statusMessage("导出成功 · " + detail);
}

void StudentEditor::importCsv()
{
    const auto path = QFileDialog::getOpenFileName(this, "导入学生数据", {}, "CSV 文件 (*.csv)");
    if (path.isEmpty()) {
        return;
    }
    const auto result = m_roster.importCsv(path);
    if (!result.fileError.isEmpty()) {
        emit statusMessage("导入失败 · " + result.fileError);
        return;
    }
    const auto summary = QString("新增 %1 条，重复 %2 条，失败 %3 条")
                             .arg(result.added).arg(result.skipped).arg(result.errors.size());
    if (result.added > 0) {
        refreshTable();
        LogManager::getInstance().addLog(OperationType::Import, m_username, summary);
    }
    if (!result.errors.isEmpty()) {
        auto *dialog = new ActionDialog(this, "导入结果");
        dialog->body()->addWidget(new ElaText(summary, 16, dialog));
        auto *details = new QPlainTextEdit(dialog);
        details->setReadOnly(true);
        details->setPlainText(result.errors.join('\n'));
        details->setMinimumSize(440, 180);
        dialog->body()->addWidget(details);
        dialog->open();
    } else {
        emit statusMessage("导入完成 · " + summary);
    }
}
