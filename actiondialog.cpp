#include "actiondialog.h"

#include "ElaPushButton.h"
#include <QHBoxLayout>
#include <QVBoxLayout>

ActionDialog::ActionDialog(QWidget *parent, const QString &title, const QString &confirmText)
    : ElaDialog(parent), m_body(new QVBoxLayout)
{
    setAttribute(Qt::WA_DeleteOnClose);
    setIsStayTop(false);
    setWindowTitle(title);
    setWindowButtonFlags(ElaAppBarType::CloseButtonHint);
    setMinimumWidth(420);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 12, 24, 20);
    layout->setSpacing(20);
    m_body->setSpacing(12);
    layout->addLayout(m_body);

    auto *buttons = new QHBoxLayout;
    buttons->addStretch();
    if (!confirmText.isEmpty()) {
        auto *cancel = new ElaPushButton("取消", this);
        cancel->setMinimumWidth(100);
        cancel->setDefault(true);
        connect(cancel, &ElaPushButton::clicked, this, &QDialog::reject);
        buttons->addWidget(cancel);
    }
    auto *confirm = new ElaPushButton(confirmText.isEmpty() ? "关闭" : confirmText, this);
    confirm->setMinimumWidth(110);
    connect(confirm, &ElaPushButton::clicked, this, &QDialog::accept);
    buttons->addWidget(confirm);
    layout->addLayout(buttons);
    layout->setSizeConstraint(QLayout::SetFixedSize);
}
