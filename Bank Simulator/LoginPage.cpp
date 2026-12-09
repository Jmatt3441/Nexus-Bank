#include "LoginPage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QRegularExpressionValidator>
#include <QRegularExpression>
#include <QApplication>

#include "Login.h"
#include "AccountManager.h"
#include "LoadAccount.h"

#include <QMessageBox>
#include <string>

// Constructor
LoginPage::LoginPage(QWidget* parent) : QWidget(parent)
{
    setupUI();
    applyStyles();
    setupConnections();
}

void LoginPage::setupUI()
{
	// Create text labels
	titleLabel = new QLabel("Welcome Back", this);
	SubtitleLabel = new QLabel("Sign in to access your bank account.", this);

	accountLabel = new QLabel("Account Number", this);
	pinLabel = new QLabel("Pin Number", this);

	// Create account number input
	accountInput = new QLineEdit(this);
	accountInput->setPlaceholderText("Enter account number");
	accountInput->setMaxLength(6);
	accountInput->setMinimumHeight(45);

	//Create PIN input
	pinInput = new QLineEdit(this);
	pinInput->setPlaceholderText("Enter your Pin");
	pinInput->setEchoMode(QLineEdit::Password);
	pinInput->setMaxLength(4);
	pinInput->setMinimumHeight(45);

	//Restric input to numbers
	accountInput->setValidator(
		new QRegularExpressionValidator(
			QRegularExpression("[0-9]{0,6}"),
			accountInput));

	pinInput->setValidator(
		new QRegularExpressionValidator(
			QRegularExpression("[0-9]{0,4}"),
			pinInput));

	// Create button
	LoginButton = new QPushButton("Sign-In", this);

	createAccountButton =
		new QPushButton("Create New Account", this);

	exitButton = new QPushButton("Exit Application", this);

	// Set button dimensions
	LoginButton->setMinimumHeight(45);
	createAccountButton->setMinimumHeight(45);
	exitButton->setMinimumHeight(45);

	// Create vertical layout
	QVBoxLayout* loginLayout = new QVBoxLayout(this);

	loginLayout->setContentsMargins(100, 50, 100, 50);
	loginLayout->setSpacing(15);

	// Add components to layout
	loginLayout->addStretch();

	loginLayout->addWidget(titleLabel);
	loginLayout->addWidget(SubtitleLabel);

	loginLayout->addSpacing(20);

	loginLayout->addWidget(accountLabel);
	loginLayout->addWidget(accountInput);

	loginLayout->addWidget(pinLabel);
	loginLayout->addWidget(pinInput);

	loginLayout->addSpacing(15);

	loginLayout->addWidget(LoginButton);
	loginLayout->addWidget(createAccountButton);
	loginLayout->addWidget(exitButton);

	//Assign unique names for styling
	setObjectName("LoginPage");

	titleLabel->setObjectName("titleLabel");
	SubtitleLabel->setObjectName("subtitleLabel");

	LoginButton->setObjectName("loginButton");
	createAccountButton->setObjectName("createAccountButton");
	exitButton->setObjectName("exitButton");

	loginLayout->addStretch();

    // Limit the width of the login components
    QWidget* formWidgets[] = {
        titleLabel,
        SubtitleLabel,
        accountLabel,
        accountInput,
        pinLabel,
        pinInput,
        LoginButton,
        createAccountButton,
        exitButton
    };

    // Center each component horizontally
    for (QWidget* widget : formWidgets)
    {
        widget->setFixedWidth(420);

        loginLayout->setAlignment(
            widget, Qt::AlignHCenter);
    }

	

}

// Builds all the background colors and box details
void LoginPage::applyStyles()
{
    setStyleSheet(R"(

/* Main Login Page */
QWidget#LoginPage {
background-color: #0F172A;

}

/* General Text Labels */
QLabel {
background-color: transparent;
color: #F8FAFC;
font-family: "Segoe UI";
font-size: 15px;
font-weight: normal;

}

/* Welcome Back Title */
QLabel#titleLabel{
font-size: 36px;
font-weight: bold;
color: #F8FAFC;

}

/* Subtitle */
QLabel#subtitleLabel {
font-size: 15px;
color: #94A3B8;

}

/* Input Fields */
QLineEdit {
    background-color: #1E293B;
    color: #F8FAFC;
    border: 1px solid #475569;
    border-radius: 8px;
    padding: 10px;
    font-family: "Segoe UI";
    font-size:16px;
    font-weight: Normal;
}

QLineEdit:focus{
    border: 2px solid #3B82F6;
}

/* General Button Styling */
QPushButton{
    color: #FFFFFF;
    border: none;
    border-radius: 8px;
    padding:10px;
    font-family: "Segoe UI";
    font-size: 15px;
    font-weight: bold;
}

/* Sign In Button */
QPushButton#loginButton{
    background-color: #2563EB;
}

QPushButton#loginButton:hover{
    background-color: #3B82F6;
}

QPushButton#loginButton:pressed{
    background-color: #1E40AF;
}

 /* Create Account Button */
        QPushButton#createAccountButton {
            background-color: #334155;
            border: 1px solid #475569;
        }

        QPushButton#createAccountButton:hover {
            background-color: #475569;
        }

        QPushButton#createAccountButton:pressed {
            background-color: #1E293B;
        }

        /* Exit Button */
        QPushButton#exitButton {
            background-color: #991B1B;
        }

        QPushButton#exitButton:hover {
            background-color: #B91C1C;
        }

        QPushButton#exitButton:pressed {
            background-color: #7F1D1D;
        }

        /* Message Box Background */
        QMessageBox {
            background-color: #0F172A;
        }

        /* Message Box Text */
        QMessageBox QLabel {
            background-color: transparent;
            color: #F8FAFC;
            font-family: "Segoe UI";
            font-size: 15px;
            font-weight: Normal;
        }

        /* Message Box OK Button */
        QMessageBox QPushButton {
            background-color: #2563EB;
            color: #FFFFFF;
            border: 1px solid #3B82F6;
            border-radius: 6px;
            min-width: 90px;
            min-height: 30px;
            padding: 8px;
            font-size: 14px;
            font-weight: bold;
        }

        QMessageBox QPushButton:hover {
            background-color: #3B82F6;
        }

        QMessageBox QPushButton:pressed {
            background-color: #1E40AF;
        }

    )");
}



// SetupConnects Function
void LoginPage::setupConnections()
{
    // Connect the Exit button
    connect(
        exitButton,
        &QPushButton::clicked,
        qApp,
        &QApplication::quit
    );

    // Connect the Sign In button
    connect(
        LoginButton,
        &QPushButton::clicked,
        this,
        &LoginPage::handleLogin);

    // Allow customers to press Enter to sign in
    connect(
        pinInput,
        &QLineEdit::returnPressed,
        this,
        &LoginPage::handleLogin);

    // Connect the Create New Account button
    connect(
        createAccountButton,
        &QPushButton::clicked,
        this,
        &LoginPage::registrationRequested);
}

void LoginPage::handleLogin()
{
    // Retrieve customer input
    std::string accountNumber =
        accountInput->text().toStdString();

    std::string pin =
        pinInput->text().toStdString();

    // Validate input length
    if (accountNumber.length() != 6 ||
        pin.length() != 4)
    {
        QMessageBox::warning(
            this,
            "Invalid Input",
            "Enter a six-digit account number "
            "and a four-digit PIN.",
            QMessageBox::Ok

        );

        return;

    }

    // Access our existing customer accounts
    std::vector<Account>& accounts = getAccounts();

    // Authenticate the customer
    int accountIndex = authenticateAccount(
        accounts,
        accountNumber,
        pin);

    // Clear the PIN field
    pinInput->clear();

    // Check authentication result
    if (accountIndex == -1)
    {
        //Increase the failed attemot counter
        failedAttempts++;

        // Calaculate remaining attempts
        int remainingAttempts =
            maxAttempts - failedAttempts;

        // Check whether the limit has been reached
        if (failedAttempts >= maxAttempts)
        {
            QMessageBox::critical(
                this,
                "Access Denied",
                "Maximum login attempts exceeded.\n"
                "The application will now close"
            );

            QApplication::quit();

            return;

        }

        // Display remaining attempts
        QMessageBox::warning(
            this,
            "Login Failed",
            QString("Incorrect account number or PIN.\n\n"
                "Remaining attempts: %1")
            .arg(remainingAttempts)
        );

        pinInput->setFocus();

        return;
    }


    // Reset failed attempts after successful login
    failedAttempts = 0;

    // Access the authenticated account
    Account& currentAccount = accounts[accountIndex];

    // Retrieve the customer's saved balance
    currentAccount.balance = loadAccount(
        currentAccount.accountNumber,
        currentAccount.balance);

    // Display successful login
    QMessageBox::information(
        this,
        "Login Successful",
        QString("Welcome to your bank account!\n\n"
            "Account Number: %1\n"
            "Available Balance: $%2")
        .arg(QString::fromStdString(
            currentAccount.accountNumber))
        .arg(currentAccount.balance)

		

    );

// Notify the main window of successful authentication
    emit loginSuccessful(accountIndex);


}

// Prepare the login screen for another customer
void LoginPage::resetLoginForm()
{
    // Clear input fields
	accountInput->clear();
    pinInput->clear();
        // Reset failed attempts
        failedAttempts = 0;

	// Set focus to the account number input
	accountInput->setFocus();
}