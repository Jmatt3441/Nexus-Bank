#pragma once

#include <QMainWindow>
#include <QStackedWidget>

#include "LoginPage.h"
#include "DashboardPage.h"
#include "RegistrationPage.h"

class BankWindow : public QMainWindow
{
public:

    explicit BankWindow(QWidget* parent = nullptr);

private:

    // Container for our graphical pages
    QStackedWidget* stackedWidget = nullptr;

    // Application pages
    LoginPage* loginPage = nullptr;
    DashboardPage* dashboardPage = nullptr;
    RegistrationPage* registrationPage = nullptr;

    // Page navigation functions
    void showDashboard(int accountIndex);
    void showLoginPage();
    void showRegistrationPage();
};