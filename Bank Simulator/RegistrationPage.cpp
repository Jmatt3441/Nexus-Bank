#include "RegistrationPage.h"
#include "Account.h"
#include "AccountManager.h"
#include "CreateAccount.h"
#include "AccountStorage.h"
#include "SaveAccount.h"

#include <QVBoxLayout>
#include <QScrollArea>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QMessageBox>
#include <vector>
#include <string>
#include <filesystem>

// CONSTRUCTOR
RegistrationPage::RegistrationPage(QWidget* parent)
	: QWidget(parent)
{
	setupUI();
	applyStyles();
	setupConnections();
}

// REGISTRATION INTERFACE
void RegistrationPage::setupUI()
{
	setObjectName("RegistrationPage");

	// Create the main page layout
	QVBoxLayout* mainLayout = new QVBoxLayout(this);

	mainLayout->setContentsMargins(0, 0, 0, 0);

	// Create a scrollable area
	QScrollArea* scrollArea = new QScrollArea(this);

	scrollArea->setWidgetResizable(true);
	scrollArea->setFrameShape(QFrame::NoFrame);

	// Create the registration content area
	QWidget* contentArea = new QWidget();

	QVBoxLayout* formLayout =
		new QVBoxLayout(contentArea);

	formLayout->setContentsMargins(30, 30, 30, 30);
	formLayout->setSpacing(10);

	// Center the form vertically when space permits
	formLayout->addStretch();

	// Create the registration title
	titleLabel = new QLabel(
		"Create Your Account",
		contentArea
	);

	titleLabel->setObjectName("registrationTitle");
	titleLabel->setAlignment(Qt::AlignCenter);

	// Create the subtitle
	subtitleLabel = new QLabel(
		"Start your banking journey today.",
		contentArea
	);

	subtitleLabel->setObjectName("registrationSubtitle");
	subtitleLabel->setAlignment(Qt::AlignCenter);



	// ======================================================
	// CUSTOMER INFORMATION
	// ======================================================

	// First Name
	firstNameLabel = new QLabel(
		"First Name",
		contentArea
	);

	firstNameInput = new QLineEdit(contentArea);

	firstNameInput->setPlaceholderText(
		"Enter your first name"
	);

	firstNameInput->setMaxLength(50);

	// Last Name
	lastNameLabel = new QLabel(
		"Last Name",
		contentArea
	);

	lastNameInput = new QLineEdit(contentArea);

	lastNameInput->setPlaceholderText(
		"Enter your last name"
	);
	lastNameInput->setMaxLength(50);

	// Email address
	emailLabel = new QLabel(
		"Email Address",
		contentArea
	);

	emailInput = new QLineEdit(contentArea);

	emailInput->setPlaceholderText(
		"Enter your email address"
	);

	emailInput->setMaxLength(254);



	// ======================================================
	// ACCOUNT SECURITY
	// ======================================================

	// Create PIN
	pinLabel = new QLabel(
		"Create PIN",
		contentArea
	);

	pinInput = new QLineEdit(contentArea);

	pinInput->setPlaceholderText(
		"Enter a 4-digit PIN"
	);

	pinInput->setMaxLength(4);
	pinInput->setEchoMode(QLineEdit::Password);

	// Confirm PIN
	confirmPinLabel = new QLabel(
		"Confirm PIN",
		contentArea
	);

	confirmPinInput = new QLineEdit(contentArea);

	confirmPinInput->setPlaceholderText(
		"Confirm your PIN"
	);

	confirmPinInput->setMaxLength(4);
	confirmPinInput->setEchoMode(QLineEdit::Password);

	// Restrict PIN fields to numerical charaters
	QRegularExpression pinPattern("[0-9]{0,4}");

	pinInput->setValidator(
		new QRegularExpressionValidator(
			pinPattern,
			pinInput
		)
	);

	confirmPinInput->setValidator(
		new QRegularExpressionValidator(
			pinPattern,
			confirmPinInput
		)
	);

	// =================================================
	// REGISTRATION BUTTON
	// =================================================

	// Create Account button
	createAccountButton = new QPushButton(
		"Create Account",
		contentArea
	);

	createAccountButton->setObjectName(
		"createAccountButton"
	);

	createAccountButton->setMinimumHeight(45);

	// Back to Login button
	backButton = new QPushButton(
		"Back to Login",
		contentArea
	);

	backButton->setObjectName("backButton");

	backButton->setMinimumHeight(45);

	// =========================================
	// ORGANIZE REGISTRATION COMPONENTS
	// =========================================

	// Store all form components
	QWidget* formWidgets[] =
	{
		titleLabel,
		subtitleLabel,
		firstNameLabel,
		firstNameInput,
		lastNameLabel,
		lastNameInput,
		emailLabel,
		emailInput,
		pinLabel,
		pinInput,
		confirmPinLabel,
		confirmPinInput,
		createAccountButton,
		backButton
	};

	// Add each component to the layout
	for (QWidget* widget : formWidgets)
	{
		widget->setFixedWidth(420);

		formLayout->addWidget(
			widget,
			0,
			Qt::AlignHCenter
		);
	}

	formLayout->addStretch();

	// Assign the contact to the scroll area
	scrollArea->setWidget(contentArea);

	// Display the scroll area
	mainLayout->addWidget(scrollArea);
}

// Apply registration styling
void RegistrationPage::applyStyles()
{
	setStyleSheet(R"(
		/* Registration page background */
QWidget#RegistrationPage {
background-color: #0F172A;
}

/* Scroll area */
QScrollArea {
	background-color: #0F172A;
	border: none;
}

QScrollArea QWidget {
background-color: #0F172A;
}

/* General text labels */
QLabel {
background-color: transparent;
color: #F8FAFC;
font-family: "Segoe UI";
font-size: 15px;
font-weight: bold;
}

/* Registration heading */
QLabel#registrationTitle {
color: #F8FAFC;
font-size: 32px;
font-weight: bold;
}

/* Registration subtitle */
QLabel#registrationSubtitle {
color: #94A3B8;
font-size: 15px;
font-weight: normal;
}

/* Customer input field */
QLineEdit {
background-color: #1E293B;
color: #FFFFFF;
border: 1px solid #475569;
border-radius: 8px;
padding: 12px;
font-size: 16px;
font-family: "Segoe UI";
}

/* Selected input field */
QLineEdit:focus {
border: 2px solid #2563EB;
}

/* General button styling */
QPushButton {
color: #FFFFFF;
border: none;
border-radius: 8px;
padding: 12px;
font-size: 16px;
font-weight: bold;
font-family: "Segoe UI";
}

 /* Create Account button */
        QPushButton#createAccountButton {
            background-color: #2563EB;
        }

        QPushButton#createAccountButton:hover {
            background-color: #1D4ED8;
        }

        QPushButton#createAccountButton:pressed {
            background-color: #1E40AF;
        }

        /* Back to Login button */
        QPushButton#backButton {
            background-color: #334155;
        }

        QPushButton#backButton:hover {
            background-color: #475569;
        }

        QPushButton#backButton:pressed {
            background-color: #1E293B;
        }

        /* Vertical scrollbar */
        QScrollBar:vertical {
            background-color: #0F172A;
            width: 10px;
            margin: 0px;
        }

        QScrollBar::handle:vertical {
            background-color: #475569;
            border-radius: 5px;
            min-height: 30px;
        }

        QScrollBar::add-line:vertical,
        QScrollBar::sub-line:vertical {
            height: 0px;
        }

        /* Message boxes */
        QMessageBox {
            background-color: #0F172A;
        }

        QMessageBox QLabel {
            color: #F8FAFC;
            font-size: 15px;
        }

        QMessageBox QPushButton {
            background-color: #2563EB;
            min-width: 80px;
        }

)");
}

// Connect registration button
void RegistrationPage::setupConnections()
{
	// Connect the Create Account button
	connect(
		createAccountButton,
		&QPushButton::clicked,
		this,
		&RegistrationPage::handleRegistration
	);

	// Connect the Back to Login button
	connect(
		backButton,
		&QPushButton::clicked,
		this,
		&RegistrationPage::handleBack
	);
}

// Process account registration
void RegistrationPage::handleRegistration()
{
	QString firstName = firstNameInput->text().trimmed();

	QString lastName = lastNameInput->text().trimmed();

	QString email = emailInput->text().trimmed();

	QString pin = pinInput->text();

	QString confirmPin = confirmPinInput->text();

	// Validate first name
	if (firstName.isEmpty())
	{
		QMessageBox::warning(
			this,
			"Registration Failed",
			"Please enter your first name."
		);

		firstNameInput->setFocus();

		return;
	}

	// Validate last name
	if (lastName.isEmpty())
	{
		QMessageBox::warning(
			this,
			"Registration Failed",
			"Please enter your last name."
		);

		lastNameInput->setFocus();

		return;
	}

	// Define an accptable email pattern
	QRegularExpression emailPattern(
		R"(^[^\s@]+@[^\s@]+\.[^\s@]+$)"
	);

	// Validate the email address
	if (!emailPattern.match(email).hasMatch())
	{
		QMessageBox::warning(
			this,
			"Registration Failed",
			"Please enter a valid email address."
		);

		emailInput->setFocus();

		return;
	}

	// Define the required PIN pattern
	QRegularExpression pinPattern("^[0-9]{4}$");

	// Validate PIN length and characters
	if (!pinPattern.match(pin).hasMatch())
	{
		QMessageBox::warning(
			this,
			"Registration Failed",
			"Your PIN must contain exactly four digits."
		);

		pinInput->setFocus();

		return;
	}

	//Prevent leading zeros in the PIN
	if (pin.startsWith("0"))
	{
		QMessageBox::warning(
			this,
			"Registration Failed",
			"Your PIN cannot begin with zero."
		);

		pinInput->setFocus();

		return;
	}

	// Verify that both PINs match
	if (pin != confirmPin)
	{
		QMessageBox::warning(
			this,
			"Registration Failed",
			"The PINs you entered do not match dummy!"
		);

		confirmPinInput->clear();

		confirmPinInput->setFocus();

		return;
	}

	// Access all existing bank accounts
	std::vector<Account>& accounts = getAccounts();

	// Create a new customer account
	Account newAccount{};

	// Assign customer information 
	newAccount.accountNumber = generateAccountNumber(accounts);
	newAccount.firstName = firstName.toStdString();
	newAccount.lastName = lastName.toStdString();
	newAccount.email = email.toStdString();
	newAccount.pin = pin.toInt();
	newAccount.balance = 0;

	// Cunstruct the new account's balance filename
	std::string filename =
		"account_" + newAccount.accountNumber + ".txt";

	// Check for an existing balance file
	std::error_code error;

	bool balanceFileExists =
		std::filesystem::exists(filename, error);

	if (error || balanceFileExists)
	{
		QMessageBox::critical(
			this,
			"Registration Failed",
			"Unable to safely initialize the account."
		);

		return;
	}

	// Create the new customers balance file
	if (!saveAccountBalance(
		newAccount.accountNumber,
		newAccount.balance))
	{
		QMessageBox::critical(
			this,
			"Registration Failed",
			"Unable to initialize your account balance."
		);

		return;
	}

	// Add the customer to the account vector
	accounts.push_back(newAccount);

	// Permanently save customer accounts
	if (!saveCustomerAccounts(accounts))
	{
		// Remove the customer from memory
		accounts.pop_back();

		// Remove the newly created balance file
		std::filesystem::remove(filename, error);

		if (error)
		{
			QMessageBox::critical(
				this,
				"Storage Error",
				"Registration failed and the balance file "
				"could not be removed."
			);

			return;
		}

		QMessageBox::critical(
			this,
			"Registration Failed",
			"Unable to save your account. Please try again."
		);

		return;
	}
	

	// Display registration confirmation 
	QMessageBox::information(
		this,
		"Account Create Successfully",
		QString(
			"Welcome to the Nexus Bank, %1 %2!\n\n"
			"Your Account Number: %3\n"
			"Available Balance: $0.00\n\n"
			"Please save your account number."
		)
		.arg(firstName)
		.arg(lastName)
		.arg(QString::fromStdString(newAccount.accountNumber))

	);

	// Clear the registration from
	resetRegistrationForm();

	// Notify BankWindow that registration succeeded
	emit registrationSuccessful();
}

//Return to Login
void RegistrationPage::handleBack()
{
	resetRegistrationForm();

	emit backToLoginRequested();
	
}

// Rest registration form
void RegistrationPage::resetRegistrationForm()
{
	firstNameInput->clear();

	lastNameInput->clear();

	emailInput->clear();

	pinInput->clear();

	confirmPinInput->clear();

	// Return keyboard focus to the first field
	firstNameInput->setFocus();


}