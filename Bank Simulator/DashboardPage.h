#pragma once
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>

class DashboardPage : public QWidget
{
	Q_OBJECT

public:
	explicit DashboardPage(
		QWidget* parent = nullptr);

	// Load authenticated customer information
	void loadCustomer(int accountIndex);

signals:
	void logoutRequested();

private:

	// Track the authenticated customer
	int currentAccountIndex = -1;

	// Dashboard labels
	QLabel* welcomeLabel = nullptr;
	QLabel* accountNumberLabel = nullptr;
	QLabel* balanceLabel = nullptr;

	// Transaction history components
	QLabel* historyTitleLabel = nullptr;
	QTableWidget* transactionTable = nullptr;

	//Dashboard buttons
	QPushButton* depositButton = nullptr;
	QPushButton* withdrawButton = nullptr;
	QPushButton* historyButton = nullptr;
	QPushButton* logoutButton = nullptr;
	QPushButton* transferButton = nullptr;

	// Dashboard setup functions
	void setupUI();
	void applyStyles();
	void setupConnections();

	// Refresh the displayed balance
	void updateBalance();

	void handleLogout();

	//Responsible for processing deposit requests	
	void handleDeposit();
	void handleWithdraw();

	//Transaction history functions
	void setupTransactionTable();
	void handleTransactionHistory();

	void handleTransfer();	
};
