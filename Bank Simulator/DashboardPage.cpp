#include "DashboardPage.h"
#include "AccountManager.h"
#include "LoadAccount.h"
#include "DepositMoney.h"
#include "SaveAccount.h"
#include "SaveTransactionHistory.h"
#include "LoadTransactionHistory.h"
#include "DateTime.h"
#include "WithdrawMoney.h"
#include "DailyWithdrawal.h"
#include "TransferMoney.h"
#include "TransferStorage.h"


#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QString>
#include <QInputDialog>
#include <QMessageBox>
#include <limits>
#include <string>
#include <vector>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QLineEdit>
#include <QRegularExpression>
#include <QApplication>


#include <QTableWidgetItem>
#include <QColor>
#include <QBrush>
#include <algorithm>

// Constructor
DashboardPage::DashboardPage(QWidget* parent)
	: QWidget(parent)
{
	setupUI();
	applyStyles();
	setupConnections();
}

// Build the graphical interface
void DashboardPage::setupUI()
{
	setObjectName("DashboardPage");

	// Create the main horizontal layout
	QHBoxLayout* mainLayout = new QHBoxLayout(this);

	mainLayout->setContentsMargins(0, 0, 0, 0);
	mainLayout->setSpacing(0);

	// ===========================================
	// SIDE BAR
	// ===========================================

	QFrame* sidebar = new QFrame(this);

	sidebar->setObjectName("sidebar");
	sidebar->setFixedWidth(250);

	QVBoxLayout* sidebarLayout =
		new QVBoxLayout(sidebar);

	sidebarLayout->setContentsMargins(20, 30, 20, 30);
	sidebarLayout->setSpacing(15);

	// Bank branding
	QLabel* bankTitle = new QLabel("NEXUS BANK", sidebar);

	bankTitle->setObjectName("bankTitle");

	// Create navigation buttons
	depositButton = new QPushButton("Deposit Money", sidebar);
	withdrawButton = new QPushButton("Withdraw Money", sidebar);
	// Create the transfer button
	transferButton = new QPushButton("Transfer Money", sidebar);
	historyButton = new QPushButton("Transaction History", sidebar);
	logoutButton = new QPushButton("Logout", sidebar);
	logoutButton->setObjectName("logoutButton");

	// set button heights
	depositButton->setMinimumHeight(48);
	withdrawButton->setMinimumHeight(45);
	historyButton->setMinimumHeight(45);
	logoutButton->setMinimumHeight(45);
	transferButton->setMinimumHeight(45);

	// Add components to sidebar
	sidebarLayout->addWidget(bankTitle);
	sidebarLayout->addSpacing(30);

	sidebarLayout->addWidget(depositButton);
	sidebarLayout->addWidget(withdrawButton);
	sidebarLayout->addWidget(transferButton);
	sidebarLayout->addWidget(historyButton);

	sidebarLayout->addStretch();

	sidebarLayout->addWidget(logoutButton);

	// =================================================
	// MAIN CONTENT AREA
	// =================================================

	QWidget* contentArea = new QWidget(this);

	QVBoxLayout* contentLayout =
		new QVBoxLayout(contentArea);

	contentLayout->setContentsMargins(40, 40, 40, 40);
	contentLayout->setSpacing(20);

	// Customer Information
	welcomeLabel = new QLabel("Account Overview", contentArea);

	welcomeLabel->setObjectName("welcomeLabel");

	accountNumberLabel =
		new QLabel("Account Number: -----", contentArea);

	accountNumberLabel->setObjectName("accountNumberLabel");

	// =================================================
	// BALANCE CARD
	// =================================================

	QFrame* balanceCard = new QFrame(contentArea);

	balanceCard->setObjectName("balanceCard");
	balanceCard->setMinimumHeight(180);

	QVBoxLayout* balanceLayout =
		new QVBoxLayout(balanceCard);

	balanceLayout->setContentsMargins(30, 25, 30, 25);

	QLabel* balanceTitle =
		new QLabel("Available Balance", balanceCard);

	balanceTitle->setObjectName("balanceTitle");

	balanceLabel = new QLabel("$0.00", balanceCard);

	balanceLabel->setObjectName("balanceLabel");

	QLabel* accountType =
		new QLabel("Personal Checking Account", balanceCard);

	balanceLayout->addWidget(balanceTitle);
	balanceLayout->addWidget(balanceLabel);
	balanceLayout->addWidget(accountType);

	// Add components to main content
	contentLayout->addWidget(welcomeLabel);
	contentLayout->addWidget(accountNumberLabel);
	contentLayout->addWidget(balanceCard);

	// Create the transaction history heading
	historyTitleLabel = new QLabel(
		"Transaction History",
		contentArea);

	historyTitleLabel->setObjectName("historyTitleLabel");

	// Create the transaction table
	transactionTable = new QTableWidget(contentArea);

	transactionTable->setObjectName("transactionTable");

	// Configure the table
	setupTransactionTable();

	// Add the history components to the dashboard
	contentLayout->addWidget(historyTitleLabel);
	contentLayout->addWidget(transactionTable, 1);

	// Combine sidebar and main content
	mainLayout->addWidget(sidebar);
	mainLayout->addWidget(contentArea, 1);





}

// Apply dashboard styling
void DashboardPage::applyStyles()
{
	setStyleSheet(R"(

        /* Main dashboard background */
        QWidget#DashboardPage {
            background-color: #0F172A;
        }

        /* Sidebar */
        QFrame#sidebar {
            background-color: #111C30;
            border-right: 1px solid #334155;
        }

        /* General text labels */
        QLabel {
            background-color: transparent;
            color: #F8FAFC;
            font-family: "Segoe UI";
            font-size: 15px;
        }

        /* Bank branding */
        QLabel#bankTitle {
            color: #60A5FA;
            font-size: 24px;
            font-weight: bold;
        }

        /* Dashboard heading */
        QLabel#welcomeLabel {
            font-size: 32px;
            font-weight: bold;
        }

        /* Customer account number */
        QLabel#accountNumberLabel {
            color: #94A3B8;
            font-size: 16px;
        }

        /* Balance card */
        QFrame#balanceCard {
            background-color: #1D4ED8;
            border-radius: 15px;
        }

        /* Available balance heading */
        QLabel#balanceTitle {
            color: #BFDBFE;
            font-size: 18px;
        }

        /* Customer balance */
        QLabel#balanceLabel {
            color: #FFFFFF;
            font-size: 48px;
            font-weight: bold;
        }

        /* Navigation buttons */
        QPushButton {
            background-color: #1E293B;
            color: #F8FAFC;
            border: 1px solid #334155;
            border-radius: 8px;
            padding: 12px;
            text-align: left;
            font-family: "Segoe UI";
            font-size: 15px;
            font-weight: bold;
        }

        QPushButton:hover {
            background-color: #334155;
        }

        QPushButton:pressed {
            background-color: #2563EB;
        }

        /* Logout button */
        QPushButton#logoutButton {
            background-color: #991B1B;
            border: none;
            text-align: center;
        }

        QPushButton#logoutButton:hover {
            background-color: #B91C1C;
        }

        QPushButton#logoutButton:pressed {
            background-color: #7F1D1D;
        }

/* Message box background */
QMessageBox {
    background-color: #0F172A;
}

/* Message box text */
QMessageBox QLabel {
    color: #F8FAFC;
    font-size: 15px;
}

/* Input dialog background */
QInputDialog {
    background-color: #0F172A;
}

/* Input dialog text */
QInputDialog QLabel {
    color: #F8FAFC;
    font-size: 15px;
}

/* Input dialog line edit */
QInputDialog QLineEdit {
    background-color: #1E293B;
    color: #FFFFFF;
    border: 1px solid #475569;
    border-radius: 6px;
    padding: 8px;
    font-size: 16px;
}

/* Input dialog amount field */
QInputDialog QSpinBox {
    background-color: #1E293B;
    color: #FFFFFF;
    border: 1px solid #475569;
    border-radius: 6px;
    padding: 8px;
    font-size: 16px;
}

QInputDialog QPushButton{
background-color: #2563EB;
color: #FFFFFF;
border-radius: 6px;
min-width: 80px;
padding: 10px;
text-align: center;
}

/* Dialog button hover */
QMessageBox QPushButton:hover,
QInputDialog QPushButton:hover {
	background-color: #1D4ED8;
}

/* Transaction history heading */
QLabel#historyTitleLabel {
    color: #F8FAFC;
    font-size: 22px;
    font-weight: bold;
}

/* Transaction history table */
QTableWidget#transactionTable {
    background-color: #111C30;
    alternate-background-color: #1E293B;
    color: #F8FAFC;
    border: 1px solid #334155;
    border-radius: 8px;
    font-family: "Segoe UI";
    font-size: 14px;
    selection-background-color: #334155;
    selection-color: #FFFFFF;
}

/* Table column headings */
QHeaderView::section {
    background-color: #1E293B;
    color: #94A3B8;
    border: none;
    border-bottom: 1px solid #334155;
    padding: 12px;
    font-weight: bold;
}

/* Transaction cells */
QTableWidget::item {
    padding: 8px;
}

    )");
}

// Connect dashboard button
void DashboardPage::setupConnections()
{
	// Connect the Logout button
	connect(
		logoutButton,
		&QPushButton::clicked,
		this,
		&DashboardPage::handleLogout
	);

	// Connect the Deposit button
	connect(
		depositButton,
		&QPushButton::clicked,
		this,
		&DashboardPage::handleDeposit
	);

	// Connect the Withdraw button
	connect(
		withdrawButton,
		&QPushButton::clicked,
		this,
		&DashboardPage::handleWithdraw
	);

	// Connect the Transfer button
	connect(
		transferButton,
		&QPushButton::clicked,
		this,
		&DashboardPage::handleTransfer
	);

	// Connect the Transaction History button
	connect(
		historyButton,
		&QPushButton::clicked,
		this,
		&DashboardPage::handleTransactionHistory
	);
}

// Load authenticated customer
void DashboardPage::loadCustomer(int accountIndex)
{
	// Access our shared accounts
	std::vector<Account>& accounts = getAccounts();

	//Validate the account index
	if (accountIndex < 0 ||
		static_cast<size_t>(accountIndex) >= accounts.size())
	{
		return;
	}

	// Store the authenticated account index
	currentAccountIndex = accountIndex;

	// Access the customers account
	Account& currentAccount = accounts[currentAccountIndex];

	// Display the customers full name
	welcomeLabel->setText(
		QString("Welcome, %1 %2")
		.arg(QString::fromStdString(currentAccount.firstName))
		.arg(QString::fromStdString(currentAccount.lastName))
	);

	// Display the account number
	accountNumberLabel->setText(
		QString("Account Number: %1")
		.arg(QString::fromStdString(
			currentAccount.accountNumber))

	);

	//Diplay the customer's balance
	updateBalance();

	// Display the customer's transaction history
	handleTransactionHistory();
}

// Refresh customer balance
void DashboardPage::updateBalance()
{
	std::vector<Account>& accounts = getAccounts();

	// Verify that a customer is authenticated
	if (currentAccountIndex < 0 ||
		static_cast<size_t>(currentAccountIndex) >= accounts.size())
	{
		return;
	}

	// Account the current account
	const Account& currentAccount =
		accounts[currentAccountIndex];

	// Format the balance as currency
	balanceLabel->setText(
		QString("$%1").arg(
			static_cast<double>(currentAccount.balance),
			0,
			'f',
			2

		)

	);


}

// End the current customer session
void DashboardPage::handleLogout()
{
	// Remove the authenticated account index
	currentAccountIndex = -1;

	// Reset the welcome heading after logout
	welcomeLabel->setText("Account Overview");


	// Clear the displayed account information
	accountNumberLabel->setText(
		"Account Number: -----"
	);

	//Reset the displayed balance
	balanceLabel->setText("$0.00");

	//Clear previous customer transaction history
	transactionTable->setRowCount(0);

	// Notify BankWindow to return to the login screen
	emit logoutRequested();
}

// Process a customer deposit
void DashboardPage::handleDeposit()
{
	//Access our shared customer accounts
	std::vector<Account>& accounts = getAccounts();

	// Verify that a customer is authenticated
	if (currentAccountIndex < 0 ||
		static_cast<size_t>(currentAccountIndex) >= accounts.size())

	{
		return;
	}

	// Access the authenticated customer's account
	Account& currentAccount =
		accounts[currentAccountIndex];

	// Determine the maximum safe deposit
	int maxDeposit =
		std::numeric_limits<int>::max() - currentAccount.balance;

	// Check whether the maximum deposit is possible
	if (maxDeposit <= 0)
	{
		QMessageBox::warning(
			this,
			"Deposit Denied",
			"Cannot deposit any more funds. Maximum balance reached."
		);
		return;
	}

	// Track whether the customer confirmed the deposit
	bool confirmed = false;

	// Display the deposit input dialog
	int amount = QInputDialog::getInt(
		this,
		"Deposit Money",
		"Enter your deposit amount ($):",
		100,
		1,
		maxDeposit,
		1,
		&confirmed
	);



	// Check whether the customer customer canceled
	if (!confirmed)
	{
		return;
	}


	// Store existing transaction information
	std::vector<int> transactionHistory;
	std::vector<int> balanceHistory;
	std::vector<std::string> dateTimeHistory;
	std::vector<std::string> transactionTypeHistory;

	int transactionCount = 0;

	// Retrieve the customer's previous transactions
	loadTransactionHistory(
		currentAccount.accountNumber,
		transactionHistory,
		balanceHistory,
		dateTimeHistory,
		transactionTypeHistory,
		transactionCount);

	// Perform the deposit
	depositMoney(currentAccount.balance, amount);

	// Save the updated account balance
	saveAccount(
		currentAccount.accountNumber,
		currentAccount.balance
	);

	// Generate the next transaction ID
	transactionCount++;


	//Retrieve the current date and time
	std::string dateTime = getDateTime();

	// Permanently record the deposit
	saveTransaction(
		currentAccount.accountNumber,
		transactionCount,
		"Deposit",
		amount,
		currentAccount.balance,
		dateTime);




	// Refresh the graphical balance
	updateBalance();

	// refresh transaction history
	handleTransactionHistory();

	// Display deposit confirmation
	QMessageBox::information(
		this,
		"Deposit Successful",
		QString(
			"Transaction ID: %1\n"
			"Transaction Type: Deposit\n"
			"Account Number: %2\n"
			"Deposit Amount: $%3\n"
			"New Balance: $%4\n"
			"Date and Time: %5"
		)
		.arg(transactionCount)
		.arg(QString::fromStdString(
			currentAccount.accountNumber))
		.arg(amount)
		.arg(currentAccount.balance)
		.arg(QString::fromStdString(dateTime))
	);

}

// Process a customer withdrawal
void DashboardPage::handleWithdraw()
{
	// Access our shared customer account
	std::vector<Account>& accounts = getAccounts();

	// Verify that a customer is authenticated
	if (currentAccountIndex < 0 ||
		static_cast<size_t>(currentAccountIndex) >= accounts.size())
	{
		return;
	}

	// Access the authenticated customer's account
	Account& currentAccount =
		accounts[currentAccountIndex];

	// Define banking restrictions
	const int maxWithdrawal = 1000;
	const int dailyWithdrawalLimit = 2000;

	// Store existing transaction information
	std::vector<int> transactionHistory;
	std::vector<int> balanceHistory;
	std::vector<std::string> dateTimeHistory;
	std::vector<std::string> transactionTypeHistory;

	int transactionCount = 0;

	// Load the customer's previous transactions
	loadTransactionHistory(
		currentAccount.accountNumber,
		transactionHistory,
		balanceHistory,
		dateTimeHistory,
		transactionTypeHistory,
		transactionCount);

	// Calaculate todays previous withdrawals
	int totalWithdrawnToday =
		calculateDailyWithdrawals(
			transactionHistory,
			dateTimeHistory,
			transactionTypeHistory
		);

	// Calculate the remaining daily allowance
	int remainingDailyLimit =
		dailyWithdrawalLimit - totalWithdrawnToday;

	// Check whether the daily limit has been reached 
	if (remainingDailyLimit <= 0)
	{
		QMessageBox::warning(
			this,
			"Withdrawal Denied",
			"You have reached your daily withdrawal limit."
		);

		return;
	}

	// Check available funds
	if (currentAccount.balance <= 0)
	{
		QMessageBox::warning(
			this,
			"Withdrawal Denied",
			"Insufficient funds."
		);

		return;
	}

	// Track customer confirmation 
	bool confirmed = false;

	//Display withdrawal dialog
	int amount = QInputDialog::getInt(
		this,
		"Withdraw Money",
		QString(
			"Available Balance: $%1\n"
			"Maximum Withdrawal: $%2\n"
			"Remaining Daily Limit: $%3\n\n"
			"Enter withdrawal amount ($):"

		)
		.arg(currentAccount.balance)
		.arg(maxWithdrawal)
		.arg(remainingDailyLimit),
		100,
		1,
		maxWithdrawal,
		1,
		&confirmed
	);

	// Check whether the customer canceled
	if (!confirmed)
	{
		return;
	}
	if (amount > currentAccount.balance)
	{
		QMessageBox::warning(
			this,
			"Withdrawal Denied",
			"Insufficient funds."
		);

		return;

	}

	// Check the remaining daily allowance
	if (amount > remainingDailyLimit)
	{
		QMessageBox::warning(
			this,
			"Withdrawal Denied",
			"This withdrawal exceeds your daily limit."
		);

		return;
	}

	// Perform the withdrawal
	withdrawMoney(currentAccount.balance, amount);

	// Save the updated account balance
	saveAccount(
		currentAccount.accountNumber,
		currentAccount.balance
	);

	// Generate the next transaction ID
	transactionCount++;

	// Retrieve the current date and time
	std::string dateTime = getDateTime();

	// Permanently record the withdrawal
	saveTransaction(
		currentAccount.accountNumber,
		transactionCount,
		"Withdrawal",
		amount,
		currentAccount.balance,
		dateTime
	);

	// Refresh the graphical dashboard
	updateBalance();

	// Refresh transaction history
	handleTransactionHistory();

	// Display the withdrawal receipt
	QMessageBox::information(
		this,
		"Withdrawal Successful",
		QString(
			"Transaction ID: %1\n"
			"Transaction Type: Withdrawal\n"
			"Account Number: %2\n"
			"Withdrawal Amount: $%3\n"
			"New Balance: $%4\n"
			"Date and Time: %5"
		)
		.arg(transactionCount)
		.arg(QString::fromStdString(
			currentAccount.accountNumber))
		.arg(amount)
		.arg(currentAccount.balance)
		.arg(QString::fromStdString(dateTime))
	);
}

// Configure the transaction history table
void DashboardPage::setupTransactionTable()
{
	// Define the number of columns
	transactionTable->setColumnCount(4);

	// Define the column headings
	transactionTable->setHorizontalHeaderLabels({
		"Transaction Type",
		"Amount",
		"Balance",
		"Date and Time"
		});

	// Start with an empty table
	transactionTable->setRowCount(0);

	// Prevent customers from editing transactions
	transactionTable->setEditTriggers(
		QAbstractItemView::NoEditTriggers);

	// Select an entire transaction
	transactionTable->setSelectionBehavior(
		QAbstractItemView::SelectRows);

	// Allow only one row to be selected
	transactionTable->setSelectionMode(
		QAbstractItemView::SingleSelection);

	// Automatically resize columns
	transactionTable->horizontalHeader()
		->setSectionResizeMode(QHeaderView::Stretch);

	// Hide the vertical row number
	transactionTable->verticalHeader()->setVisible(false);

	// Alternate row background colors
	transactionTable->setAlternatingRowColors(true);

	// Remove grid lines
	transactionTable->setShowGrid(false);
}

// Display the customer's transaction history
void DashboardPage::handleTransactionHistory()
{
	// Access our shared customer accounts
	std::vector<Account>& accounts = getAccounts();

	// Clear existing table records
	transactionTable->setRowCount(0);

	// Verify that a customer is authenticated
	if (currentAccountIndex < 0 ||
		static_cast<size_t>(currentAccountIndex) >= accounts.size())
	{
		return;
	}

	// Access the authenticated customer's account
	Account& currentAccount =
		accounts[currentAccountIndex];

	// Store existing transaction information
	std::vector<int> transactionHistory;
	std::vector<int> balanceHistory;
	std::vector<std::string> dateTimeHistory;
	std::vector<std::string> transactionTypeHistory;

	int transactionCount = 0;

	// Load the customer's previous transactions
	loadTransactionHistory(
		currentAccount.accountNumber,
		transactionHistory,
		balanceHistory,
		dateTimeHistory,
		transactionTypeHistory,
		transactionCount);

	// Determine the number of complete records
	int rowCount = static_cast<int>(
		std::min({
			transactionHistory.size(),
			balanceHistory.size(),
			dateTimeHistory.size(),
			transactionTypeHistory.size()
			})
		);

	// Create table rows
	transactionTable->setRowCount(rowCount);

	// Populate the transaction table
	for (int row = 0; row < rowCount; row++)
	{
		// Display newest transaction first
		int i = rowCount - 1 - row;

		int amount = transactionHistory[i];
		int balance = balanceHistory[i];

		// Retrieve the actual transaction type
		const std::string& storedType =
			transactionTypeHistory[i];

		QString transactionType;
		QString amountText;

		// Determine the transaction type
		if (storedType == "Deposit")
		{
			transactionType = "Deposit";
		}
		else if (storedType == "Withdrawal")
		{
			transactionType = "Withdrawal";
		}
		else if (storedType == "TransferIn")
		{
			transactionType = "Transfer In";
		}
		else if (storedType == "TransferOut")
		{
			transactionType = "Transfer Out";
		}
		else
		{
			transactionType = "Unknown";
		}

		// Format the transaction amount
		if (amount > 0)
		{
			amountText = QString("+$%1.00").arg(amount);
		}
		else
		{
			amountText = QString("-$%1.00")
				.arg(-static_cast<long long>(amount));
		}

		// Create individual table cells
		QTableWidgetItem* typeItem =
			new QTableWidgetItem(transactionType);

		QTableWidgetItem* amountItem =
			new QTableWidgetItem(amountText);

		QTableWidgetItem* balanceItem =
			new QTableWidgetItem(
				QString("$%1.00").arg(balance)
			);

		QTableWidgetItem* dateTimeItem =
			new QTableWidgetItem(
				QString::fromStdString(
					dateTimeHistory[i]
				).trimmed()
			);
		// Color-code incoming and outgoing funds
		if (amount > 0)
		{
			amountItem->setForeground(
				QBrush(QColor("#4ADE80")) // Green for deposits
			);
		}
		else
		{
			amountItem->setForeground(
				QBrush(QColor("#F87171")) // Red for withdrawals
			);
		}

		// Insert transaction data into the table
		transactionTable->setItem(row, 0, typeItem);
		transactionTable->setItem(row, 1, amountItem);
		transactionTable->setItem(row, 2, balanceItem);
		transactionTable->setItem(row, 3, dateTimeItem);
	}

}

void DashboardPage::handleTransfer()
{
	// Access our shared customer accounts
	std::vector<Account>& accounts = getAccounts();

	// Verify that a customer is authenticated
	if (currentAccountIndex < 0 ||
		static_cast<size_t>(currentAccountIndex) >= accounts.size())
	{
		return;
	}

	// Track whether the customer confirmed
	bool confirmed = false;

	// Request the recipients account number
	QString recipientAccountNumber =
		QInputDialog::getText(
			this,
			"Transfer Money",
			"Enter the recipient's account number:",
			QLineEdit::Normal,
			"",
			&confirmed
		);

	// Check whether the customer canceled
	if (!confirmed)
	{
		return;
	}

	// Remove unnecessary whitespace
	recipientAccountNumber = recipientAccountNumber.trimmed();

	// Define the required account number format
	QRegularExpression accountPattern("^[0-9]{6}$");

	// Validate the account number format
	if (!accountPattern.match(recipientAccountNumber).hasMatch())
	{
		QMessageBox::warning(
			this,
			"Transfer Denied",
			"Account number must contain exactly 6 digits."
		);

		return;
	}

	// Locate the recipient's account index
	int recipientIndex = findAccountIndex(
		recipientAccountNumber.toStdString()
	);

	// Check whether the recipient account exists
	if (recipientIndex == -1)
	{
		QMessageBox::warning(
			this,
			"Transfer Denied",
			"Recipient account not found."
		);
		return;
	}

	// Prevent transfer to the customer own account
	if (recipientIndex == currentAccountIndex)
	{
		QMessageBox::warning(
			this,
			"Transfer Denied",
			"You cannot transfer money to your own account."
		);

		return;
	}

	// Access the authenticated senders account 
	Account& senderAccount =
		accounts[currentAccountIndex];

	// Access the recipient's account
	Account& recipientAccount = accounts[recipientIndex];

	// Retrieve the recipient's full name
	QString recipientName =
		QString::fromStdString(
			recipientAccount.firstName + " " +
			recipientAccount.lastName
		);

	// Display the recipients information for confirmation
	QMessageBox::information(
		this,
		"Recipient Verification",
		QString(
			"Recipient account successfully located.\n\n"
			"Recipient Name: %1\n"
			"Recipient Account Number: %2"
		)

		.arg(recipientName)
		.arg(recipientAccountNumber)
	);

	// Reset the confirmation variable
	confirmed = false;

	// Request the transfer amount 
	int amount = QInputDialog::getInt(
		this,
		"Transfer Money",
		QString(
			"Recipient: %1\n"
			"Account Number: %2\n"
			"Available Balance: $%3\n\n"
			"Enter the transfer amount ($):"
		)
		.arg(recipientName)
		.arg(recipientAccountNumber)
		.arg(senderAccount.balance),
		100,
		1,
		std::numeric_limits<int>::max(),
		1,
		&confirmed
	);

	// Check whether the customer canceled
	if (!confirmed)
	{
		return;
	}

	// Reject invalid transfer amounts
	if (amount <= 0)
	{
		QMessageBox::warning(
			this,
			"Transfer Denied",
			"Transfer amount must be greater than zero."
		);
		return;
	}

	// Load and validate the recipient's saved balance
	int recipientBalance = 0;
	if (!loadAccountBalance(recipientAccount.accountNumber, recipientBalance))
	{
		QMessageBox::critical(this, "Balance Loading Error",
			"Unable to retrieve the recipient's account balance.\n\n"
			"The transfer has been canceled.");
		return;
	}

	// Load and validate the sender's saved balance
	int senderBalance = 0;
	if (!loadAccountBalance(senderAccount.accountNumber, senderBalance))
	{
		QMessageBox::critical(this, "Balance Loading Error",
			"Unable to retrieve your account balance.\n\n"
			"The transfer has been canceled.");
		return;
	}

	// Reject stale balances
	if (senderAccount.balance != senderBalance)
	{
		QMessageBox::warning(this, "Balance Mismatch",
			"Your account balance has changed.\n\n"
			"Please log out and sign in again.");
		return;
	}

	// Reject invalid account balance
	if (senderAccount.balance < 0 ||
		recipientBalance < 0)
	{
		QMessageBox::warning(
			this,
			"Transfer Denied",
			"An invalid account balance was detected."
		);

		return;
	}

	// Verify that the sender has sufficient funds
	if (amount > senderAccount.balance)
	{
		QMessageBox::warning(
			this,
			"Transfer Denied",
			QString(
				"insufficient funds. \n\n"
				"Available Balance: $%1\n"
				"Requested Transfer: $%2"
			)
			.arg(senderAccount.balance)
			.arg(amount)
		);

		return;
	}

	// Prevent recipient balance overflow
	if (amount > std::numeric_limits<int>::max()
		- recipientBalance)
	{
		QMessageBox::warning(
			this,
			"Transfer Denied",
			"The transfer would exceed the recipient's "
			"maximum account balance."
		);

		return;
	}

	// Display the proposed transfer information
	QMessageBox::StandardButton confirmation =
		QMessageBox::question(
			this,
			"Confirm Transfer",
			QString(
				"Please confirm the transfer details:\n\n"
				"Recipient Name: %1\n"
				"Account Number: %2\n"
				"Transfer Amount: $%3\n"
				"Your New Balance: $%4\n\n"
				"Do you want to proceed with the transfer?"
			)
			.arg(recipientName)
			.arg(recipientAccountNumber)
			.arg(amount)
			.arg(senderAccount.balance - amount),
			QMessageBox::Yes | QMessageBox::No,
			QMessageBox::No
		);

	// Check whether the customer approved the transfer
	if (confirmation != QMessageBox::Yes)
	{
		return;
	}

	// Store transaction history information
	std::vector<int> transactionHistory;
	std::vector<int> balanceHistory;
	std::vector<std::string> dateTimeHistory;
	std::vector<std::string> transactionTypeHistory;

	// Seperate transaction counters for both accounts
	int senderTransactionCount = 0;
	int recipientTransactionCount = 0;

	// Load the senders transaction history
	loadTransactionHistory(
		senderAccount.accountNumber,
		transactionHistory,
		balanceHistory,
		dateTimeHistory,
		transactionTypeHistory,
		senderTransactionCount);

	// Load the recipients transaction history
	loadTransactionHistory(
		recipientAccount.accountNumber,
		transactionHistory,
		balanceHistory,
		dateTimeHistory,
		transactionTypeHistory,
		recipientTransactionCount);

	// Prevent transaction ID overflow
	if (senderTransactionCount == std::numeric_limits<int>::max() ||
		recipientTransactionCount == std::numeric_limits<int>::max())
	{
		QMessageBox::warning(
			this,
			"Transfer Denied",
			"The maximum transaction ID has been reached."
		);

		return;
	}

	// Generate the next transaction IDs
	int senderTransactionID = senderTransactionCount + 1;
	int recipientTransactionID = recipientTransactionCount + 1;

	// Retrieve one timestamp for both transactions
	std::string dateTime = getDateTime();

	// Create temporary copies of both accounts
	Account testSender = senderAccount;
	Account testRecipient = recipientAccount;

	// Assign the recipients latest saved balance
	testRecipient.balance = recipientBalance;

	// Test the transfer operation
	bool transferSuccessful = transferMoney(
		testSender,
		testRecipient,
		amount
	);

	// Verify that the transfer succeeded
	if (!transferSuccessful)
	{
		QMessageBox::warning(
			this,
			"Transfer Failed",
			"Unable to complete the transfer test."
		);

		return;
	}

	// Prepare the permanent transfer record
	TransferRecord transfer{};

	// Store both account numbers
	transfer.senderAccountNumber =
		senderAccount.accountNumber;

	transfer.recipientAccountNumber =
		recipientAccount.accountNumber;

	// Store the transfer amount
	transfer.amount = amount;

	// Store the original balances
	transfer.senderOriginalBalance = senderBalance;
	transfer.recipientOriginalBalance = recipientBalance;

	// Store the calculated new balances
	transfer.senderNewBalance = testSender.balance;
	transfer.recipientNewBalance = testRecipient.balance;

	// Store both transaction IDs
	transfer.senderTransactionID = senderTransactionID;
	transfer.recipientTransactionID = recipientTransactionID;

	// Store the transaction timestamp
	transfer.dateTime = dateTime;

	// Permanently save the financial transfer
	if (!saveTransferBalances(transfer))
	{
		// Disable further dashboard operations
		setEnabled(false);

		QMessageBox::critical(
			this,
			"Transfer Storage Error",
			"The transfer could not be fully confirmed.\n\n"
			"Banking operations have been suspended.\n"
			"Restart the application to check for recovery."
		);

		QApplication::exit(1);

		return;
	}

	// Update the actual customer account objects
	senderAccount.balance = transfer.senderNewBalance;
	recipientAccount.balance = transfer.recipientNewBalance;

	// Refresh the graphical dashboard
	updateBalance();

	// Refresh the sender's transaction history
	handleTransactionHistory();

	// Display the permanent transfer receipt
	QMessageBox::information(
		this,
		"Transfer Successful",
		QString(
			"TRANSFER RECEIPT\n"
			"___________________________________________\n\n"
			"Transaction ID: %1\n"
			"Transaction Type: Transfer Out\n\n"
			"Sender Account: %2\n"
			"Recipient Name: %3\n"
			"Recipient Account: %4\n\n"
			"Transfer Amount: $%5.00\n"
			"Previous Balance: $%6.00\n"
			"Available Balance: $%7.00\n"
			"Date amd Time: %8\n"
			"Status: Completed\n\n"
			"Thank you for choosing Nexus Bank.")

		.arg(transfer.senderTransactionID)
		.arg(QString::fromStdString(
			transfer.senderAccountNumber))
		.arg(recipientName)
		.arg(QString::fromStdString(
			transfer.recipientAccountNumber))
		.arg(transfer.amount)
		.arg(transfer.senderOriginalBalance)
		.arg(transfer.senderNewBalance)
		.arg(QString::fromStdString(
			transfer.dateTime))
	);
}
