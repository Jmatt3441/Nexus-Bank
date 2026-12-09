
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <filesystem>
#include <limits>
#include <fstream>
#include <QApplication>
#include <QMessageBox>
#include <exception>



#include "TransactionHistory.h"
#include "Login.h"
#include "WithdrawMoney.h"
#include "DepositMoney.h"
#include "CheckBalance.h"
#include "Exit.h"
#include "SaveAccount.h"
#include "LoadAccount.h"
#include "TransactionReceipt.h"
#include "SaveTransactionHistory.h"
#include "LoadTransactionHistory.h"
#include "DateTime.h"
#include "DailyWithdrawal.h"
#include "Account.h"
#include "WelcomeMenu.h"
#include "CreateAccount.h"
#include "BankWindow.h"
#include "AccountManager.h"
#include "TransferStorage.h"

using namespace std;

// ==========================================
// DISPLAY BANKING MENU
// ==========================================

void displayMenu()
{
    cout << "\n==== BANKING MENU ====\n";
    cout << "1. Withdraw Money\n";
    cout << "2. Deposit Money\n";
    cout << "3. Check Balance\n";
    cout << "4. Transaction History\n";
    cout << "5. Logout\n";
    cout << "6. Exit Program\n";
}


// ==========================================
// MAIN FUNCTION
// ==========================================

int consoleMain()
{
    std::cout << "BANKING SIMULATOR STARTED\n";

    std::vector<Account>& accounts = getAccounts();

    cout << "\nCustomer Account Information ";

    cout << "Account Number: "
        << accounts[0].accountNumber << "\n";

    cout << "Account Balance: $"
        << accounts[0].balance << "\n";

    // Display the current working directory
    cout << "Working Directory: "
        << std::filesystem::current_path().string()
        << "\n";

    // Controls the entire banking application
    bool applicationRunning = true;

    while (applicationRunning)
    {

        // ======================================
        // WELCOME SIMULATOR
        // ======================================
        
        displayWelcomeMenu();

        int welcomeChoice = 0;

        std::cout << "Enter your Choice: ";
        std::cin >> welcomeChoice;

        //Validate Keyboard input
        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Invalid input. Please enter a number.\n";

            continue;

        }

        //Clear remaining input before login
        std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(), '\n');
     
        // Create New Account
        if (welcomeChoice == 2)
        {
            createAccount(accounts);

            continue;
        }

    //Exit the application
    if (welcomeChoice == 3)
    {
        std::cout << "\n Thank you for using the Banking Simulator. \n";

        applicationRunning = false;
         
        break;
    }

    //Validate menu selection
    if (welcomeChoice != 1)
    {
        std::cout << "Invalid menu selection. Try again.\n";

        continue;
    }



        // ======================================
        // LOGIN
        // ======================================

        int accountIndex = login(accounts);

        if (accountIndex == -1)
        {
            return 0;
        }

        //Reference the authinticated customer
        Account& currentAccount = accounts[accountIndex];

        // Reference the authenticated customer account
        std::cout << "Authenticated account: "
            << accounts[accountIndex].accountNumber
            << "\n";

        std::cout << "DEBUG Login completed successfully\n";

        // ======================================
        // ACCOUNT INFORMATION
        // ======================================

        // Load the previously saved balance
        int accountBalance = loadAccount(
            currentAccount.accountNumber,
            currentAccount.balance);

        // Update the customer account object
        currentAccount.balance = accountBalance;

        cout << "DEBUG Loaded account balance: $"
            << accountBalance << "\n";

        // Withdrawal limits
        const int maxWithdrawal = 1000;
        const int dailyWithdrawalLimit = 2000;

        int totalWithdrawnToday = 0;

        // Transaction variables
        int withdrawAmount = 0;
        int depositAmount = 0;
        int transactionCount = 0;

        // Menu variables
        int keepRunning = 1;
        int choice = 0;

        // Transaction history
        vector<int> transactionHistory;
        vector<int> balanceHistory;
        vector<string> dateTimeHistory;

        loadTransactionHistory(
            currentAccount.accountNumber,
            transactionHistory,
            balanceHistory,
            dateTimeHistory,
            transactionCount);

        totalWithdrawnToday = calculateDailyWithdrawals(
            transactionHistory,
            dateTimeHistory);

        //Sotres current date and time mm/dd/yyyy format
        string lastCheckedDate = getDateTime().substr(0, 10);


        // ======================================
        // MAIN BANKING LOOP
        // ======================================

        while (keepRunning == 1)
        {
            string currentDate = getDateTime().substr(0, 10);

            if (currentDate != lastCheckedDate)
            {
                totalWithdrawnToday = calculateDailyWithdrawals(
                    transactionHistory,
                    dateTimeHistory
                );

                lastCheckedDate = currentDate;
            }
            displayMenu();

            cout << "Enter your choice: ";
            cin >> choice;

            // Validate menu input
            if (cin.fail())
            {
                cout << "Invalid input. Please enter a number.\n";

                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                continue;
            }


            // ==================================
            // CHOICE 1: WITHDRAW MONEY
            // ==================================

            if (choice == 1)
            {
                cout << "Enter withdrawal amount: ";

                string withdrawalInput;

                getline(cin >> ws, withdrawalInput);

                stringstream inputStream(withdrawalInput);

                char extraCharacter;

                // Validate withdrawal input
                if (!(inputStream >> withdrawAmount) ||
                    (inputStream >> extraCharacter))
                {
                    cout << "Invalid input. Enter numbers only.\n";
                    continue;
                }

                // Check withdrawal conditions
                if (withdrawAmount > 0 &&
                    withdrawAmount <= accountBalance &&
                    withdrawAmount <= maxWithdrawal &&
                    totalWithdrawnToday + withdrawAmount <= dailyWithdrawalLimit)
                {
                    // Perform withdrawal
                    withdrawMoney(accountBalance, withdrawAmount);

                    // Save updated account balance
                    saveAccount(currentAccount.accountNumber, accountBalance);

                    // Update daily withdrawal total
                    totalWithdrawnToday += withdrawAmount;

                    // Update transaction counter
                    transactionCount++;

                    // Get the current date and time once
                    string dateTime = getDateTime();

                    // Print withdrawal receipt
                    printReceipt(transactionCount, "Withdrawal",
                        withdrawAmount, accountBalance, dateTime);

                    // Save transaction
                    saveTransaction(currentAccount.accountNumber, transactionCount,
                        "Withdrawal", withdrawAmount, accountBalance, dateTime);

                    // Store transaction history
                    transactionHistory.push_back(-withdrawAmount);
                    balanceHistory.push_back(accountBalance);
                    dateTimeHistory.push_back(" " + dateTime);

                    // Display updated information
                    cout << "Remaining balance: $"
                        << accountBalance << "\n";

                    cout << "Remaining daily withdrawal allowance: $"
                        << dailyWithdrawalLimit - totalWithdrawnToday
                        << "\n";
                }

                // Invalid withdrawal amount
                else if (withdrawAmount <= 0)
                {
                    cout << "Invalid withdrawal amount.\n";
                }

                // Per-transaction limit exceeded
                else if (withdrawAmount > maxWithdrawal)
                {
                    cout << "Withdrawal denied. Maximum withdrawal is $"
                        << maxWithdrawal << ".\n";
                }

                // Daily withdrawal limit exceeded
                else if (totalWithdrawnToday + withdrawAmount >
                    dailyWithdrawalLimit)
                {
                    cout << "Withdrawal denied. Daily withdrawal limit of $"
                        << dailyWithdrawalLimit << " exceeded.\n";
                }

                // Insufficient funds
                else
                {
                    cout << "Insufficient funds.\n";
                }
            }


            // ==================================
            // CHOICE 2: DEPOSIT MONEY
            // ==================================

            else if (choice == 2)
            {
                cout << "Enter deposit amount: ";

                string depositInput;

                getline(cin >> ws, depositInput);

                stringstream inputStream(depositInput);

                char extraCharacter;

                // Validate deposit input
                if (!(inputStream >> depositAmount) ||
                    (inputStream >> extraCharacter))
                {
                    cout << "Invalid input. Enter numbers only.\n";
                    continue;
                }

                // Check deposit amount
                if (depositAmount > 0 &&
                    depositAmount <= numeric_limits<int>::max() - accountBalance)
                {
                    // Perform deposit
                    depositMoney(accountBalance, depositAmount);

                    // Save updated balance
                    saveAccount(currentAccount.accountNumber, accountBalance);

                    // Update transaction counter
                    transactionCount++;

                    // Get the current date and time once
                    string dateTime = getDateTime();

                    // Print deposit receipt
                    printReceipt(transactionCount, "Deposit",
                        depositAmount, accountBalance, dateTime);

                    //Save transaction
                    saveTransaction(currentAccount.accountNumber, transactionCount, "Deposit",
                        depositAmount, accountBalance, dateTime);

                    // Store transaction history
                    transactionHistory.push_back(depositAmount);
                    balanceHistory.push_back(accountBalance);
                    dateTimeHistory.push_back(" " + dateTime);



                    // Display updated balance
                    cout << "New Balance: $"
                        << accountBalance << "\n";
                }
                else
                {
                    cout << "Invalid deposit amount or balance limit exceeded.\n";
                }
            }


            // ==================================
            // CHOICE 3: CHECK ACCOUNT BALANCE
            // ==================================

            else if (choice == 3)
            {
                displayBalance(accountBalance);

                cout << "Daily withdrawal limit: $"
                    << dailyWithdrawalLimit << "\n";

                cout << "Withdrawn today: $"
                    << totalWithdrawnToday << "\n";

                cout << "Remaining daily withdrawal allowance: $"
                    << dailyWithdrawalLimit - totalWithdrawnToday
                    << "\n";
            }


            // ==================================
            // CHOICE 4: TRANSACTION HISTORY
            // ==================================

            else if (choice == 4)
            {
                displayTransactionHistory(
                    transactionHistory,
                    balanceHistory,
                    dateTimeHistory
                );
            }

            // ==================================
            // CHOICE 5: LOGOUT
            // ==================================
            else if (choice == 5)
            {
                std::cout << "\nLogging out of account...\n";
                std::cout << "Logout sucessful.\n\n";

                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n');

                keepRunning = 0;
                }


            // ==================================
            // CHOICE 6: EXIT PROGRAM
            // ==================================

            else if (choice == 6)
            {
                exitBanking(transactionCount);

                keepRunning = 0;
                applicationRunning = false;
            }

            // ==================================
            // INVALID MENU SELECTION
            // ==================================

            else
            {
                cout << "Invalid menu selection. Try again.\n";
            }

        } // End banking session loop

    }// End application loop

    return 0;

} // End main()

int main(int argc, char* argv[])
{
    // Initialize the Qt application
    QApplication app(argc, argv);

    try
    {
        // Initialize customer accounts
        getAccounts();

        // Recovery any unfinished financial transfer
        if (!recoverPendingTransfer())
        {
            QMessageBox::critical(
                nullptr,
                "Transfer Recovery Error",
                "An unfinished financial transfer could"
                "not be recovered.\n\n"
                "Banking operations have been disabled"
                "to protect account balance."
            );

            return 1;
        }


        // Create the anking window
        BankWindow bankWindow;

        bankWindow.show();

        return app.exec();
    }

    catch (const std::exception& error)
    {
        QMessageBox::critical(
            nullptr,
            "Startup Error",
            error.what()
        );

        return 1;
    }
}