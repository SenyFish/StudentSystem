#pragma once

#include "ElaDialog.h"

class QVBoxLayout;

// 通过公开的 ElaDialog 接口组合内容和操作区，只有确认操作才显示取消键。
class ActionDialog final : public ElaDialog
{
public:
    explicit ActionDialog(QWidget *parent, const QString &title, const QString &confirmText = {});
    QVBoxLayout *body() const { return m_body; }

private:
    QVBoxLayout *m_body;
};
