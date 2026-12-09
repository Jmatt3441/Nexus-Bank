#pragma once

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>

class RegistrationPage : public QWidget
{
	Q_OBJECT

public:
	// Constructor
	explicit RegistrationPage(
		QWidget* parent = nullptr
	);

	// Clear registration form
	void resetRegistrationForm();

signals:
		//Return to the login page
	void backToLoginRequested();

	// Notify BankWindoe of successful registration
	void registrationSuccessful();

private:
	// Registration headings
	QLabel* titleLabel = nullptr;
	QLabel* subtitleLabel = nullptr;

	// Customer information labels
	QLabel* firstNameLabel = nullptr;
	QLabel* lastNameLabel = nullptr;
	QLabel* emailLabel = nullptr;
	QLabel* pinLabel = nullptr;
	QLabel* confirmPinLabel = nullptr;

	// Customer input fields
	QLineEdit* firstNameInput = nullptr;
	QLineEdit* lastNameInput = nullptr;
	QLineEdit* emailInput = nullptr;
	QLineEdit* pinInput = nullptr;
	QLineEdit* confirmPinInput = nullptr;

	// Registration buttons
	QPushButton* createAccountButton = nullptr;
	QPushButton* backButton = nullptr;

	// Page setup functions
	void setupUI();
	void applyStyles();
	void setupConnections();

	// Registration processing
	void handleRegistration();
	void handleBack();


};
