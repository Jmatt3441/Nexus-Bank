#pragma once

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>

class LoginPage : public QWidget
{
    Q_OBJECT

public:

    explicit LoginPage(QWidget* parent = nullptr);

    // Reset the login form
	void resetLoginForm();

signals:

    // Notify BankWindow of successful authentication
    void loginSuccessful(int accountIndex);

   // Notify BankWindow of registration request
    void registrationRequested();

private:

    // Login attempt tracking
    int failedAttempts = 0;
    const int maxAttempts = 3;

    // Text labels
    QLabel* titleLabel = nullptr;
    QLabel* SubtitleLabel = nullptr;
    QLabel* accountLabel = nullptr;
    QLabel* pinLabel = nullptr;

    // Input fields
    QLineEdit* accountInput = nullptr;
    QLineEdit* pinInput = nullptr;

    // Buttons
    QPushButton* LoginButton = nullptr;
    QPushButton* createAccountButton = nullptr;
    QPushButton* exitButton = nullptr;

    // Interface setup functions
    void setupUI();
    void applyStyles();
    void setupConnections();

    // Authentication function
    void handleLogin();
};