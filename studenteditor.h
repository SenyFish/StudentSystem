#pragma once

#include <QSet>
#include <QWidget>

class ElaComboBox;
class ElaLineEdit;
class ElaSpinBox;
class ElaTableView;
class QStandardItemModel;
class StudentRoster;

class StudentEditor final : public QWidget
{
    Q_OBJECT

public:
    StudentEditor(StudentRoster &roster, const QString &username, QWidget *parent);

signals:
    void statusMessage(const QString &message);

private:
    QWidget *createForm();
    QWidget *createTable();
    void refreshTable(const QString &keyword = {});
    void loadStudent(const QString &id);
    void clearForm();
    void saveStudent(bool editing);
    void search();
    QSet<QString> selectedIds() const;
    void confirmDelete(bool batch);
    void changeMajor();
    void importCsv();
    void exportCsv();

    StudentRoster &m_roster;
    const QString m_username;
    QString m_editingId;
    ElaLineEdit *m_id;
    ElaLineEdit *m_name;
    ElaComboBox *m_gender;
    ElaSpinBox *m_age;
    ElaComboBox *m_major;
    ElaLineEdit *m_search;
    ElaTableView *m_table;
    QStandardItemModel *m_model;
};
