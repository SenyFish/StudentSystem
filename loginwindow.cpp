#include "loginwindow.h"

#include "actiondialog.h"
#include "cardwidget.h"
#include "student.h"
#include "usermanager.h"

#include "ElaLineEdit.h"
#include "ElaPushButton.h"
#include "ElaText.h"
#include <QIcon>
#include <QPropertyAnimation>
#include <QVBoxLayout>

LoginWindow::LoginWindow(const StudentRoster &roster, QWidget *parent)
    : ElaWindow(parent), m_roster(roster)
{
    setWindowTitle("学生信息管理系统 - 登录");
    resize(1200, 800);
    setMinimumSize(660, 650);
    setIsNavigationBarEnable(false);
    setWindowButtonFlag(ElaAppBarType::RouteBackButtonHint, false);
    setWindowButtonFlag(ElaAppBarType::RouteForwardButtonHint, false);
    setUserInfoCardVisible(false);
    setupUI();
}

void LoginWindow::setupUI()
{
    auto *page = new QWidget(this);
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(24, 12, 24, 12);
    layout->addStretch();

    m_loginCard = new CardWidget(page);
    m_loginCard->setFixedWidth(580);
    m_loginCard->setBorderRadius(20);
    auto *card = new QVBoxLayout(m_loginCard);
    card->setContentsMargins(60, 36, 60, 36);
    card->setSpacing(18);

    auto *logo = new QLabel(m_loginCard);
    logo->setPixmap(QIcon(":/icon.ico").pixmap(70, 70));
    card->addWidget(logo, 0, Qt::AlignHCenter);
    auto *title = new ElaText("学生信息管理系统", 26, m_loginCard);
    title->setStyleSheet("font-weight: bold; color: #667eea;");
    title->setWordWrap(false);
    card->addWidget(title, 0, Qt::AlignHCenter);
    m_feedback = new ElaText("请登录您的账户", 15, m_loginCard);
    m_feedback->setWordWrap(false);
    card->addWidget(m_feedback, 0, Qt::AlignHCenter);
    card->addSpacing(8);

    m_usernameInput = new ElaLineEdit(m_loginCard);
    m_usernameInput->setPlaceholderText("请输入学号（7位数字）或用户名");
    m_usernameInput->setFixedHeight(48);
    m_passwordInput = new ElaLineEdit(m_loginCard);
    m_passwordInput->setPlaceholderText("请输入密码（学生可留空）");
    m_passwordInput->setEchoMode(QLineEdit::Password);
    m_passwordInput->setFixedHeight(48);
    card->addWidget(m_usernameInput);
    card->addWidget(m_passwordInput);
    connect(m_usernameInput, &ElaLineEdit::returnPressed, this, [this] {
        m_passwordInput->setFocus();
    });
    connect(m_passwordInput, &ElaLineEdit::returnPressed, this, &LoginWindow::onLoginButtonClicked);

    auto *login = new ElaPushButton("登 录", m_loginCard);
    login->setFixedHeight(52);
    login->setBorderRadius(10);
    login->setLightDefaultColor(QColor("#5866ca"));
    login->setDarkDefaultColor(QColor("#5866ca"));
    login->setLightHoverColor(QColor("#6475da"));
    login->setDarkHoverColor(QColor("#6475da"));
    login->setLightPressColor(QColor("#4957b9"));
    login->setDarkPressColor(QColor("#4957b9"));
    login->setLightTextColor(Qt::white);
    login->setDarkTextColor(Qt::white);
    connect(login, &ElaPushButton::clicked, this, &LoginWindow::onLoginButtonClicked);
    card->addWidget(login);

    auto *accounts = new ElaPushButton("账号说明", m_loginCard);
    accounts->setFixedHeight(40);
    connect(accounts, &ElaPushButton::clicked, this, &LoginWindow::onAccountInfoButtonClicked);
    card->addWidget(accounts);

    layout->addWidget(m_loginCard, 0, Qt::AlignCenter);
    layout->addStretch();
    auto *copyright = new ElaText("© 2025 学生信息管理系统", 12, page);
    copyright->setWordWrap(false);
    layout->addWidget(copyright, 0, Qt::AlignHCenter);
    addPageNode("登录", page, ElaIconType::House);
    m_usernameInput->setFocus();
}

void LoginWindow::onLoginButtonClicked()
{
    const QString input = m_usernameInput->text().trimmed();
    if (input.isEmpty()) {
        showLoginError("请输入学号或用户名");
        return;
    }

    User user;
    if (UserManager::getInstance().authenticate(input, m_passwordInput->text(), m_roster, user)) {
        m_passwordInput->clear();
        emit loginSuccess(user);
        return;
    }

    showLoginError(Student::isValidId(input) ? "学号或密码错误" : "用户名或密码错误");
    m_passwordInput->clear();
    m_usernameInput->setFocus();
}

void LoginWindow::showLoginError(const QString &message)
{
    m_feedback->setStyleSheet("color: #df435d;");
    m_feedback->setText(message);
    auto *shake = new QPropertyAnimation(m_loginCard, "pos", m_loginCard);
    shake->setDuration(500);
    const QPoint origin = m_loginCard->pos();
    shake->setKeyValueAt(0, origin);
    shake->setKeyValueAt(0.1, origin + QPoint(-10, 0));
    shake->setKeyValueAt(0.3, origin + QPoint(10, 0));
    shake->setKeyValueAt(0.5, origin + QPoint(-10, 0));
    shake->setKeyValueAt(0.7, origin + QPoint(10, 0));
    shake->setKeyValueAt(0.9, origin + QPoint(-5, 0));
    shake->setKeyValueAt(1.0, origin);
    shake->start(QAbstractAnimation::DeleteWhenStopped);
}

void LoginWindow::onAccountInfoButtonClicked()
{
    auto *dialog = new ActionDialog(this, "账号说明");
    auto section = [dialog](const QString &title, const QString &text) {
        auto *heading = new ElaText(title, 17, dialog);
        heading->setStyleSheet("font-weight: bold; color: #667eea;");
        dialog->body()->addWidget(heading);
        auto *description = new ElaText(text, 15, dialog);
        description->setWordWrap(false);
        dialog->body()->addWidget(description);
    };
    section("学生", "使用名册中的 7 位学号登录，密码可留空或填写学号。\n只能查看自己的信息。");
    section("教师", "用户名和密码相同，只能查看本专业的学生。\n"
                    "teacher　计算机科学\nteacher2　软件工程\nteacher3　信息安全");
    section("管理员", "用户名和密码均为 root，可管理全部学生及导入导出 CSV。");
    dialog->open();
}
