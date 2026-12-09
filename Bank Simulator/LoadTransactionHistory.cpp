#include "LoadTransactionHistory.h"
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

// =================================================
// ORIGINAL TRANSACTION HISTORY FUNCTION
// Five parameters
// =================================================

void loadTransactionHistory(
    const std::string& accountNumber,
    std::vector<int>& transactionHistory,
    std::vector<int>& balanceHistory,
    std::vector<std::string>& dateTimeHistory,
    int& transactionCount)
{
    // Temporary vector for transaction types
    std::vector<std::string> transactionTypeHistory;

    // Call the overloaded function
    loadTransactionHistory(
        accountNumber,
        transactionHistory,
        balanceHistory,
        dateTimeHistory,
        transactionTypeHistory,
        transactionCount
    );
}


// =================================================
// OVERLOADED TRANSACTION HISTORY FUNCTION
// Six parameters
// =================================================

void loadTransactionHistory(
    const std::string& accountNumber,
    std::vector<int>& transactionHistory,
    std::vector<int>& balanceHistory,
    std::vector<std::string>& dateTimeHistory,
    std::vector<std::string>& transactionTypeHistory,
    int& transactionCount)
{
    // Clear previously loaded information
    transactionHistory.clear();
    balanceHistory.clear();
    dateTimeHistory.clear();
    transactionTypeHistory.clear();

    transactionCount = 0;

    // Generate the transaction filename
    std::string fileName =
        "transactions_" + accountNumber + ".txt";

    // Open the transaction file
    std::ifstream historyFile(fileName);

    if (!historyFile.is_open())
    {
        return;
    }

    std::string line;

    // Read each transaction individually
    while (std::getline(historyFile, line))
    {
        std::istringstream record(line);

        int id = 0;
        int amount = 0;
        int balance = 0;

        std::string type;
        std::string dateTime;

        // Extract transaction information
        if (!(record >> id >> type >> amount >> balance))
        {
            continue;
        }

        // Retrieve the transaction timestamp
        std::getline(record >> std::ws, dateTime);

        // Validate the transaction ID
        if (id <= 0)
        {
            continue;
        }

        // Track the highest transaction ID
        if (id > transactionCount)
        {
            transactionCount = id;
        }

        // Validate transaction information
        if (amount < 0 ||
            balance < 0 ||
            dateTime.empty())
        {
            continue;
        }

        // Determine the transaction direction
        if (type == "Withdrawal" ||
            type == "TransferOut")
        {
            amount = -amount;
        }
        else if (type != "Deposit" &&
            type != "TransferIn")
        {
            continue;
        }

        // Store transaction information
        transactionHistory.push_back(amount);
        balanceHistory.push_back(balance);
        dateTimeHistory.push_back(dateTime);
        transactionTypeHistory.push_back(type);
    }

    historyFile.close();
}