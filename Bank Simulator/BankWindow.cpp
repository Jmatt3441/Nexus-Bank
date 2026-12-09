#include "BankWindow.h"

BankWindow::BankWindow(QWidget* parent)
    : QMainWindow(parent)
{
    // Configure the main window
    setWindowTitle("Bank Simulator");

    resize(1150, 650);

    setMinimumSize(900, 600);

    setStyleSheet(
        "QMainWindow { background-color: #0F172A; }");

    // Create the stacked widget
    stackedWidget = new QStackedWidget(this);

    // Create our application pages
    loginPage = new LoginPage(stackedWidget);

    dashboardPage = new DashboardPage(stackedWidget);

    registrationPage = new RegistrationPage(stackedWidget);



    // Add pages to the stacked widget
    stackedWidget->addWidget(loginPage);

    stackedWidget->addWidget(dashboardPage);

    stackedWidget->addWidget(registrationPage);

    // Display the stacked widget
    setCentralWidget(stackedWidget);

    // Display the login page first
    stackedWidget->setCurrentWidget(loginPage);

    // Connect successful authentication to the dashboard
    connect(
        loginPage,
        &LoginPage::loginSuccessful,
        this,
        &BankWindow::showDashboard
    );

	// Connect logout request to the login page
    connect(
        dashboardPage,
        &DashboardPage::logoutRequested,
        this,
        &BankWindow::showLoginPage
    );

    // Open the registration page
    connect(
        loginPage,
        &LoginPage::registrationRequested,
        this,
        &BankWindow::showRegistrationPage);

    // Return to the login page
    connect(
        registrationPage,
        &RegistrationPage::backToLoginRequested,
        this,
        &BankWindow::showLoginPage);

    // Return to login after successful registration
    connect(
        registrationPage,
        &RegistrationPage::registrationSuccessful,
        this,
        &BankWindow::showLoginPage);
}

// Display the customer dashboard
void BankWindow::showDashboard(int accountIndex)
{
    dashboardPage->loadCustomer(accountIndex);

    stackedWidget->setCurrentWidget(dashboardPage);
}

// Return to the login screen
void BankWindow::showLoginPage()
{
    stackedWidget->setCurrentWidget(loginPage);

	loginPage->resetLoginForm();    
}

// Display the registion page
void BankWindow::showRegistrationPage()
{
    // Clear previous registration information
    registrationPage->resetRegistrationForm();

    // Switch to the registration page
    stackedWidget->setCurrentWidget(registrationPage);
}