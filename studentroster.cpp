#include "studentroster.h"

#include <algorithm>

StudentRoster::StudentRoster()
    : m_students{
        Student("2021001", "张三", "男", 20, "计算机科学"),
        Student("2021006", "孙八", "男", 19, "计算机科学"),
        Student("2021011", "周九", "女", 21, "计算机科学"),
        Student("2021016", "吴十", "男", 20, "计算机科学"),
        Student("2021002", "李四", "女", 19, "软件工程"),
        Student("2021007", "郑一", "女", 20, "软件工程"),
        Student("2021012", "王二", "男", 22, "软件工程"),
        Student("2021017", "冯三", "女", 19, "软件工程"),
        Student("2021003", "王五", "男", 21, "信息安全"),
        Student("2021008", "陈四", "男", 20, "信息安全"),
        Student("2021013", "褚五", "女", 21, "信息安全"),
        Student("2021018", "卫六", "男", 22, "信息安全"),
        Student("2021004", "赵六", "女", 20, "数据科学"),
        Student("2021009", "蒋七", "女", 19, "数据科学"),
        Student("2021014", "沈八", "男", 21, "数据科学"),
        Student("2021019", "韩九", "女", 20, "数据科学"),
        Student("2021005", "钱七", "男", 22, "人工智能"),
        Student("2021010", "杨十", "男", 20, "人工智能"),
        Student("2021015", "朱一", "女", 19, "人工智能"),
        Student("2021020", "秦二", "男", 21, "人工智能"),
        Student("2021021", "尤三", "男", 20, "网络工程"),
        Student("2021022", "许四", "女", 19, "网络工程"),
        Student("2021023", "何五", "男", 22, "网络工程"),
        Student("2021024", "吕六", "女", 20, "物联网工程"),
        Student("2021025", "施七", "男", 21, "物联网工程"),
        Student("2021026", "张八", "女", 19, "物联网工程"),
        Student("2021027", "孔九", "男", 20, "电子信息工程"),
        Student("2021028", "曹十", "女", 22, "电子信息工程"),
        Student("2021029", "严一", "男", 21, "电子信息工程"),
        Student("2021030", "华二", "女", 19, "通信工程"),
        Student("2021031", "金三", "男", 20, "通信工程"),
        Student("2021032", "魏四", "女", 21, "通信工程"),
        Student("2021033", "陶五", "男", 22, "自动化"),
        Student("2021034", "姜六", "女", 20, "自动化"),
        Student("2021035", "戚七", "男", 19, "自动化")
    }
{
}

const QStringList &StudentRoster::majors()
{
    static const QStringList names = {
        "计算机科学", "软件工程", "信息安全", "数据科学", "人工智能",
        "网络工程", "物联网工程", "电子信息工程", "通信工程", "自动化"
    };
    return names;
}

const Student *StudentRoster::find(const QString &id) const
{
    for (const auto &student : m_students) {
        if (student.getId() == id) {
            return &student;
        }
    }
    return nullptr;
}

QVector<Student> StudentRoster::visibleTo(const User &user) const
{
    if (user.getRole() == UserRole::Admin) {
        return m_students;
    }
    QVector<Student> visible;
    if (user.getRole() == UserRole::Student) {
        if (const auto *student = find(user.getStudentId())) {
            visible.append(*student);
        }
    } else if (user.getRole() == UserRole::Teacher && !user.getMajor().isEmpty()) {
        for (const auto &student : m_students) {
            if (student.getMajor() == user.getMajor()) {
                visible.append(student);
            }
        }
    }
    return visible;
}

QString StudentRoster::save(const Student &student, const QString &originalId)
{
    if (const auto error = student.validationError(); !error.isEmpty()) {
        return error;
    }
    if (student.getId() != originalId && find(student.getId())) {
        return "该学号已存在";
    }
    if (originalId.isEmpty()) {
        m_students.append(student);
        return {};
    }
    for (auto &current : m_students) {
        if (current.getId() == originalId) {
            current = student;
            return {};
        }
    }
    return "未找到要修改的学生";
}

int StudentRoster::remove(const QSet<QString> &ids)
{
    return static_cast<int>(m_students.removeIf([&ids](const Student &student) {
        return ids.contains(student.getId());
    }));
}

int StudentRoster::changeMajor(const QSet<QString> &ids, const QString &major)
{
    int count = 0;
    for (auto &student : m_students) {
        if (ids.contains(student.getId())) {
            student.setMajor(major);
            ++count;
        }
    }
    return count;
}

void StudentRoster::sortById()
{
    std::sort(m_students.begin(), m_students.end(), [](const Student &a, const Student &b) {
        return a.getId() < b.getId();
    });
}

StudentCsv::ImportResult StudentRoster::importCsv(const QString &path)
{
    return StudentCsv::read(path, m_students);
}
