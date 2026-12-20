#include "loginwindow.h"
#include "cardwidget.h"
#include "ElaLineEdit.h"
#include "ElaPushButton.h"
#include "ElaText.h"
#include "ElaMessageBar.h"
#include "ElaContentDialog.h"
#include "ElaApplication.h"
#include "usermanager.h"
#include "mainwindow.h"
#include "student.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGraphicsDropShadowEffect>
#include <QIcon>
#include <QPixmap>
#include <QRegularExpression>

LoginWindow::LoginWindow(QWidget *parent)
    : ElaWindow(parent)
    , m_loginCard(nullptr)
    , m_logoLabel(nullptr)
    , m_titleLabel(nullptr)
    , m_subtitleLabel(nullptr)
    , m_loginWidget(nullptr)
    , m_usernameInput(nullptr)
    , m_passwordInput(nullptr)
    , m_mainWindow(nullptr)
    , m_loginButton(nullptr)
    , m_accountInfoButton(nullptr)
{
    // 配置 ElaWindow
    setWindowTitle("学生信息管理系统 - 登录");
    setWindowIcon(QIcon(":/icon.ico"));
    resize(900, 700);
    setMinimumSize(800, 650);
    
    // 禁用导航栏
    setIsNavigationBarEnable(false);
    
    // 隐藏用户信息卡
    setUserInfoCardVisible(false);
    
    setupUI();
}

LoginWindow::~LoginWindow()
{
}

void LoginWindow::setupUI()
{
    // 创建中心容器
    QWidget *centralWidget = new QWidget(this);
    
    // 主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(50, 50, 50, 50);
    mainLayout->setSpacing(0);
    
    // 上方弹簧
    mainLayout->addStretch(1);
    
    // 创建登录卡片
    m_loginCard = new CardWidget(centralWidget);
    m_loginCard->setFixedSize(580, 600);
    m_loginCard->setBorderRadius(20);
    
    // 卡片内容容器
    QWidget *cardContentWidget = new QWidget(m_loginCard);
    QVBoxLayout *cardWrapperLayout = new QVBoxLayout(m_loginCard);
    cardWrapperLayout->setContentsMargins(0, 0, 0, 0);
    cardWrapperLayout->setSpacing(0);
    cardWrapperLayout->addWidget(cardContentWidget);
    
    // 卡片内部布局
    QVBoxLayout *cardLayout = new QVBoxLayout(cardContentWidget);
    cardLayout->setContentsMargins(60, 50, 60, 50);
    cardLayout->setSpacing(20);
    
    // Logo
    m_logoLabel = new QLabel(cardContentWidget);
    m_logoLabel->setAlignment(Qt::AlignCenter);
    QPixmap iconPixmap(":/icon.ico");
    if (!iconPixmap.isNull()) {
        m_logoLabel->setPixmap(iconPixmap.scaled(70, 70, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        m_logoLabel->setFixedHeight(75);
    } else {
        m_logoLabel->setStyleSheet("QLabel { color: #667eea; font-size: 56px; }");
        m_logoLabel->setText("🎓");
        m_logoLabel->setFixedHeight(70);
    }
    cardLayout->addWidget(m_logoLabel);
    cardLayout->addSpacing(10);
    
    // 标题
    m_titleLabel = new QLabel("学生信息管理系统", cardContentWidget);
    m_titleLabel->setAlignment(Qt::AlignCenter);
    m_titleLabel->setStyleSheet(R"(
        QLabel {
            color: #667eea;
            font-size: 26px;
            font-weight: bold;
            font-family: "Microsoft YaHei UI", sans-serif;
            letter-spacing: 1px;
        }
    )");
    cardLayout->addWidget(m_titleLabel);
    
    // 副标题
    m_subtitleLabel = new QLabel("请登录您的账户", cardContentWidget);
    m_subtitleLabel->setAlignment(Qt::AlignCenter);
    m_subtitleLabel->setStyleSheet(R"(
        QLabel {
            color: #8B95A5;
            font-size: 14px;
            font-family: "Microsoft YaHei UI", sans-serif;
        }
    )");
    cardLayout->addWidget(m_subtitleLabel);
    cardLayout->addSpacing(10);
    
    // ===== 登录界面 =====
    m_loginWidget = new QWidget(cardContentWidget);
    QVBoxLayout *loginLayout = new QVBoxLayout(m_loginWidget);
    loginLayout->setSpacing(15);
    loginLayout->setContentsMargins(0, 0, 0, 0);
    
    // 学号/用户名输入
    m_usernameInput = new ElaLineEdit(m_loginWidget);
    m_usernameInput->setPlaceholderText("请输入学号（7位数字）或用户名");
    m_usernameInput->setFixedHeight(50);
    m_usernameInput->clear();
    m_usernameInput->setStyleSheet(R"(
        ElaLineEdit {
            font-size: 15px;
            padding: 0 18px;
            border: 2px solid transparent;
            border-radius: 10px;
            background-color: rgba(102, 126, 234, 0.08);
        }
        ElaLineEdit:focus {
            border: 2px solid #667eea;
            background-color: rgba(102, 126, 234, 0.12);
        }
    )");
    loginLayout->addWidget(m_usernameInput);
    
    // 密码输入
    m_passwordInput = new ElaLineEdit(m_loginWidget);
    m_passwordInput->setPlaceholderText("请输入密码（学生密码与学号相同）");
    m_passwordInput->setEchoMode(QLineEdit::Password);
    m_passwordInput->setFixedHeight(50);
    m_passwordInput->clear();
    m_passwordInput->setStyleSheet(R"(
        ElaLineEdit {
            font-size: 15px;
            padding: 0 18px;
            border: 2px solid transparent;
            border-radius: 10px;
            background-color: rgba(102, 126, 234, 0.08);
        }
        ElaLineEdit:focus {
            border: 2px solid #667eea;
            background-color: rgba(102, 126, 234, 0.12);
        }
    )");
    connect(m_passwordInput, &ElaLineEdit::returnPressed, this, &LoginWindow::onLoginButtonClicked);
    loginLayout->addWidget(m_passwordInput);
    
    loginLayout->addSpacing(10);
    
    // 登录按钮
    m_loginButton = new ElaPushButton("登 录", m_loginWidget);
    m_loginButton->setFixedHeight(52);
    m_loginButton->setStyleSheet(R"(
        ElaPushButton {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                                       stop:0 #667eea, stop:1 #764ba2);
            color: white;
            font-size: 17px;
            font-weight: bold;
            border-radius: 12px;
        }
        ElaPushButton:hover {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                                       stop:0 #7a8df5, stop:1 #8a5bb8);
        }
    )");
    connect(m_loginButton, &ElaPushButton::clicked, this, &LoginWindow::onLoginButtonClicked);
    loginLayout->addWidget(m_loginButton);
    
    loginLayout->addSpacing(8);
    
    // 账号说明按钮
    m_accountInfoButton = new ElaPushButton("账号说明", m_loginWidget);
    m_accountInfoButton->setFixedHeight(40);
    m_accountInfoButton->setStyleSheet(R"(
        ElaPushButton {
            background-color: transparent;
            color: #667eea;
            font-size: 14px;
            border: 1px solid #667eea;
            border-radius: 8px;
        }
        ElaPushButton:hover {
            background-color: rgba(102, 126, 234, 0.1);
        }
    )");
    connect(m_accountInfoButton, &ElaPushButton::clicked, this, &LoginWindow::onAccountInfoButtonClicked);
    loginLayout->addWidget(m_accountInfoButton);
    
    cardLayout->addWidget(m_loginWidget);
    
    // 将登录卡片添加到主布局
    QHBoxLayout *cardHLayout = new QHBoxLayout();
    cardHLayout->addStretch();
    cardHLayout->addWidget(m_loginCard);
    cardHLayout->addStretch();
    
    mainLayout->addLayout(cardHLayout);
    mainLayout->addStretch(1);
    
    // 底部版权信息
    QLabel *copyrightLabel = new QLabel("© 2025 学生信息管理系统", centralWidget);
    copyrightLabel->setAlignment(Qt::AlignCenter);
    copyrightLabel->setStyleSheet(R"(
        QLabel {
            color: #BDC3C7;
            font-size: 12px;
            padding: 10px;
        }
    )");
    mainLayout->addWidget(copyrightLabel);
    
    // 设置中心部件
    setCentralWidget(centralWidget);
    
    if (m_usernameInput) {
        m_usernameInput->setFocus();
    }
}

void LoginWindow::onLoginButtonClicked()
{
    QString input = m_usernameInput->text().trimmed();
    QString password = m_passwordInput->text();
    
    if (input.isEmpty()) {
        showLoginError("请输入学号或用户名");
        return;
    }
    
    User user;
    bool loginOk = false;
    
    // 判断输入的是学号（7位数字）还是用户名
    QRegularExpression idPattern("^\\d{7}$");
    if (idPattern.match(input).hasMatch()) {
        // 输入的是学号，按学号登录
        qDebug() << "尝试按学号登录:" << input;
        
        // 密码默认为学号
        if (password.isEmpty()) {
            password = input;
            m_passwordInput->setText(password);
        }
        
        loginOk = UserManager::getInstance().loginByStudentId(input, password, user);
        
        // 如果按学号登录失败，尝试自动创建学生账户
        if (!loginOk && m_mainWindow) {
            Student* student = m_mainWindow->getStudentById(input);
            if (student) {
                // 学号在学生列表中，自动创建学生账户（密码为学号）
                QString username = "student_" + input;  // 生成唯一用户名
                QString realName = student->getName();
                
                // 检查用户名是否已存在，如果存在则使用学号作为用户名
                if (UserManager::getInstance().userExists(username)) {
                    username = input;
                }
                
                // 自动注册学生账户（密码为学号）
                if (UserManager::getInstance().registerUser(username, input, UserRole::Student, realName, input)) {
                    // 注册成功后再次登录
                    loginOk = UserManager::getInstance().loginByStudentId(input, input, user);
                    if (loginOk) {
                        ElaMessageBar::success(ElaMessageBarType::TopRight, "账户已创建", 
                                              QString("已为您自动创建账户，欢迎 %1！\n密码与学号相同：%2").arg(realName).arg(input), 
                                              4000, this);
                    }
                }
            }
        }
    } else {
        // 输入的是用户名，按用户名登录（用于管理员和教师）
        qDebug() << "尝试按用户名登录:" << input;
        loginOk = UserManager::getInstance().login(input, password, user);
    }
    
    if (loginOk) {
        ElaMessageBar::success(ElaMessageBarType::TopRight, "登录成功", 
                              QString("欢迎，%1（%2）！").arg(user.getRealName()).arg(user.getRoleString()), 
                              2000, this);
        
        // 保存当前用户到UserManager
        UserManager::getInstance().setCurrentUser(user);
        
        // 传递用户名（如果是学号登录，传递用户名）
        emit loginSuccess(user.getUsername());
    } else {
        if (idPattern.match(input).hasMatch()) {
            showLoginError("学号或密码错误！\n提示：学生账户密码与学号相同");
        } else {
            showLoginError("用户名或密码错误！");
        }
        m_passwordInput->clear();
        m_usernameInput->setFocus();
    }
}

void LoginWindow::showLoginError(const QString &message)
{
    ElaMessageBar::error(ElaMessageBarType::TopRight, "登录失败", message, 3000, this);
    
    // 抖动效果
    QPropertyAnimation *shakeAnim = new QPropertyAnimation(m_loginCard, "pos");
    shakeAnim->setDuration(500);
    shakeAnim->setLoopCount(1);
    
    QPoint originalPos = m_loginCard->pos();
    shakeAnim->setKeyValueAt(0, originalPos);
    shakeAnim->setKeyValueAt(0.1, originalPos + QPoint(-10, 0));
    shakeAnim->setKeyValueAt(0.3, originalPos + QPoint(10, 0));
    shakeAnim->setKeyValueAt(0.5, originalPos + QPoint(-10, 0));
    shakeAnim->setKeyValueAt(0.7, originalPos + QPoint(10, 0));
    shakeAnim->setKeyValueAt(0.9, originalPos + QPoint(-5, 0));
    shakeAnim->setKeyValueAt(1.0, originalPos);
    
    shakeAnim->start(QAbstractAnimation::DeleteWhenStopped);
}

void LoginWindow::onAccountInfoButtonClicked()
{
    // 创建账号说明对话框
    ElaContentDialog* dialog = new ElaContentDialog(this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->setMiddleButtonVisible(false);
    dialog->setWindowTitle("账号说明");
    dialog->resize(600, 500);
    
    QWidget* dialogWidget = new QWidget(dialog);
    QVBoxLayout* dialogLayout = new QVBoxLayout(dialogWidget);
    dialogLayout->setSpacing(20);
    dialogLayout->setContentsMargins(30, 30, 30, 30);
    
    // 标题
    ElaText* titleText = new ElaText("账号登录说明", dialogWidget);
    titleText->setTextPixelSize(20);
    titleText->setStyleSheet("font-weight: bold; color: #667eea;");
    dialogLayout->addWidget(titleText);
    
    dialogLayout->addSpacing(10);
    
    // 学生账号说明
    QWidget* studentSection = new QWidget(dialogWidget);
    QVBoxLayout* studentLayout = new QVBoxLayout(studentSection);
    studentLayout->setSpacing(8);
    studentLayout->setContentsMargins(0, 0, 0, 0);
    
    ElaText* studentTitle = new ElaText("📚 学生账号", studentSection);
    studentTitle->setTextPixelSize(16);
    studentTitle->setStyleSheet("font-weight: bold; color: #2c3e50;");
    studentLayout->addWidget(studentTitle);
    
    ElaText* studentInfo = new ElaText(
        "• 登录方式：使用学号登录（7位数字）\n"
        "• 密码：与学号相同\n"
        "• 示例：学号 2021001，密码 2021001\n"
        "• 权限：只能查看和修改自己的信息\n"
        "• 说明：首次登录时系统会自动创建账户", studentSection);
    studentInfo->setTextPixelSize(14);
    studentInfo->setStyleSheet("color: #34495e; line-height: 1.6;");
    studentLayout->addWidget(studentInfo);
    
    dialogLayout->addWidget(studentSection);
    dialogLayout->addSpacing(15);
    
    // 教师账号说明
    QWidget* teacherSection = new QWidget(dialogWidget);
    QVBoxLayout* teacherLayout = new QVBoxLayout(teacherSection);
    teacherLayout->setSpacing(8);
    teacherLayout->setContentsMargins(0, 0, 0, 0);
    
    ElaText* teacherTitle = new ElaText("👨‍🏫 教师账号", teacherSection);
    teacherTitle->setTextPixelSize(16);
    teacherTitle->setStyleSheet("font-weight: bold; color: #2c3e50;");
    teacherLayout->addWidget(teacherTitle);
    
    ElaText* teacherInfo = new ElaText(
        "• 登录方式：使用学号登录（7位数字）\n"
        "• 密码：与学号相同\n"
        "• 默认账号：\n"
        "  - teacher / teacher（计算机科学专业）\n"
        "  - teacher2 / teacher2（软件工程专业）\n"
        "  - teacher3 / teacher3（信息安全专业）\n"
        "• 权限：只能查看和管理自己专业的学生", teacherSection);
    teacherInfo->setTextPixelSize(14);
    teacherInfo->setStyleSheet("color: #34495e; line-height: 1.6;");
    teacherLayout->addWidget(teacherInfo);
    
    dialogLayout->addWidget(teacherSection);
    dialogLayout->addSpacing(15);
    
    // 管理员账号说明
    QWidget* adminSection = new QWidget(dialogWidget);
    QVBoxLayout* adminLayout = new QVBoxLayout(adminSection);
    adminLayout->setSpacing(8);
    adminLayout->setContentsMargins(0, 0, 0, 0);
    
    ElaText* adminTitle = new ElaText("👑 管理员账号", adminSection);
    adminTitle->setTextPixelSize(16);
    adminTitle->setStyleSheet("font-weight: bold; color: #2c3e50;");
    adminLayout->addWidget(adminTitle);
    
    ElaText* adminInfo = new ElaText(
        "• 登录方式：使用用户名登录\n"
        "• 默认账号：root / root\n"
        "• 权限：拥有全部权限，可以管理所有学生", adminSection);
    adminInfo->setTextPixelSize(14);
    adminInfo->setStyleSheet("color: #34495e; line-height: 1.6;");
    adminLayout->addWidget(adminInfo);
    
    dialogLayout->addWidget(adminSection);
    dialogLayout->addSpacing(15);
    
    // 提示信息
    ElaText* tipText = new ElaText("💡 提示：学生使用学号登录，密码与学号相同；教师和管理员使用用户名登录", dialogWidget);
    tipText->setTextPixelSize(13);
    tipText->setStyleSheet("color: #e74c3c; font-weight: bold;");
    dialogLayout->addWidget(tipText);
    
    dialogLayout->addStretch();
    
    dialog->setCentralWidget(dialogWidget);
    dialog->setLeftButtonText("关闭");
    dialog->setRightButtonText("");
    
    dialog->exec();
}
