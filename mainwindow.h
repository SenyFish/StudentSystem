#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "ElaComboBox.h"
#include "ElaContentDialog.h"
#include "ElaLineEdit.h"
#include "ElaMessageBar.h"
#include "ElaPushButton.h"
#include "ElaScrollArea.h"
#include "ElaSpinBox.h"
#include "ElaTableView.h"
#include "ElaText.h"
#include "ElaWindow.h"
#include "cardwidget.h"
#include "flatcardwidget.h"
#include "student.h"
#include "user.h"

#include <QGridLayout>
#include <QLabel>
#include <QStandardItemModel>
#include <QVector>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public ElaWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void setUserRole(UserRole role, const QString &studentId = "", const QString &major = "");
    Student* getStudentById(const QString &studentId);
    void showForUser(UserRole role, const QString &studentId = "", const QString &major = "");

private slots:
    void onAddStudent();
    void onDeleteStudent();
    void onModifyStudent();
    void onSearchStudent();
    void onClearInput();
    void onRefreshTable();
    void onSortById();
    void onTableItemClicked(int row, int column);
    void onExportCSV();
    void onImportCSV();
    void onBatchDelete();
    void onBatchModifyMajor();
    void onStudentEditInfo();

private:
    void initUI();
    void initTable();
    void updateTable();
    void updateCardView();
    void clearInputFields();
    bool validateInput();
    int findStudentById(const QString &id);
    void loadSampleStudents();
    void showStartupMessage();
    void resetMajorOptions();

private:
    Ui::MainWindow *ui;

    ElaTableView *tableWidget;
    QStandardItemModel *tableModel;
    ElaLineEdit *lineEditId;
    ElaLineEdit *lineEditName;
    ElaComboBox *comboBoxGender;
    ElaSpinBox *spinBoxAge;
    ElaComboBox *comboBoxMajor;
    ElaLineEdit *lineEditSearch;

    ElaPushButton *btnAdd;
    ElaPushButton *btnDelete;
    ElaPushButton *btnModify;
    ElaPushButton *btnSearch;
    ElaPushButton *btnClear;
    ElaPushButton *btnRefresh;
    ElaPushButton *btnSort;
    ElaPushButton *btnExport;
    ElaPushButton *btnImport;
    ElaPushButton *btnBatchDelete;
    ElaPushButton *btnBatchModify;

    QVector<Student> students;
    QString currentEditingStudentId;
    UserRole currentUserRole;
    QString currentUserStudentId;
    QString currentUserMajor;

    QWidget* m_leftCardWidget;
    QWidget* m_rightCardWidget;
    QWidget* m_cardViewWidget;
    ElaScrollArea* m_cardScrollArea;
    QWidget* m_cardContainer;
    QGridLayout* m_cardLayout;
};

#endif // MAINWINDOW_H
