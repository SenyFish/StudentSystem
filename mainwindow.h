#pragma once

#include "ElaWindow.h"

class StudentRoster;
class User;

class MainWindow final : public ElaWindow
{
    Q_OBJECT

public:
    MainWindow(StudentRoster &roster, const User &user, QWidget *parent = nullptr);
};
