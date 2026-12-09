#include "SaveTransactionHistory.h"
#include <fstream>
#include <string>
#include <filesystem>
#include <sstream>
#include <vector>

#include "DateTime.h"

using namespace std;

void saveTransaction(
	const std::string accountNumber,
	int transactionID,
	std::string transactionType,
	int amount,
	int balance,
	std::string dateTime)

{
	std::string fileName = "transactions_" + accountNumber + ".txt";

	std::ofstream historyFile(fileName, std::ios::app);

	if (historyFile.is_open())
	{
		historyFile << transactionID << " "
			<< transactionType << " "
			<< amount << " "
			<< balance << " "
			<< dateTime << "\n";

		historyFile.close();
	}
}

// Permanently save a transaction without creating duplicates
bool saveTransactionSafely(
    const std::string& accountNumber,
    int transactionID,
    const std::string& transactionType,
    int amount,
    int balance,
    const std::string& dateTime)
{
    // Validate the account number
    if (accountNumber.length() != 6 ||
        accountNumber.find_first_not_of("0123456789") !=
        std::string::npos)
    {
        return false;
    }

    // Validate transaction information
    if (transactionID <= 0 ||
        amount <= 0 ||
        balance < 0 ||
        dateTime.find_first_not_of(" \t\r\n") ==
        std::string::npos ||
        dateTime.find_first_of("\r\n") !=
        std::string::npos)
    {
        return false;
    }

    // Validate the transaction type
    if (transactionType != "Deposit" &&
        transactionType != "Withdrawal" &&
        transactionType != "TransferOut" &&
        transactionType != "TransferIn")
    {
        return false;
    }

    // Create the file names
    std::string fileName =
        "transactions_" + accountNumber + ".txt";

    std::string tempFileName =
        "transactions_" + accountNumber + ".tmp";

    // Store existing transaction records
    std::vector<std::string> existingRecords;

    std::error_code error;

    bool fileExists =
        std::filesystem::exists(fileName, error);

    if (error)
    {
        return false;
    }

    // Track whether this transaction already exists
    bool transactionExists = false;

    // Read the existing transaction history
    if (fileExists)
    {
        std::ifstream historyFile(fileName);

        if (!historyFile.is_open())
        {
            return false;
        }

        std::string line;

        while (std::getline(historyFile, line))
        {
            std::istringstream record(line);

            int savedID = 0;
            int savedAmount = 0;
            int savedBalance = 0;

            std::string savedType;
            std::string savedDateTime;

            // Extract the saved transaction information
            if (!(record >> savedID
                >> savedType
                >> savedAmount
                >> savedBalance))
            {
                return false;
            }

            // Retrieve the complete timestamp
            std::getline(record >> std::ws,
                savedDateTime);

            // Reject invalid existing records
            if (savedID <= 0 ||
                savedAmount < 0 ||
                savedBalance < 0 ||
                savedDateTime.empty())
            {
                return false;
            }

            // Check whether the transaction ID exists
            if (savedID == transactionID)
            {
                // Reject conflicting or duplicate records
                if (transactionExists ||
                    savedType != transactionType ||
                    savedAmount != amount ||
                    savedBalance != balance ||
                    savedDateTime != dateTime)
                {
                    return false;
                }

                transactionExists = true;
            }

            // Preserve the existing transaction
            existingRecords.push_back(line);
        }

        // Verify that reading completed successfully
        if (historyFile.bad() || !historyFile.eof())
        {
            return false;
        }

        historyFile.close();
    }

    // The identical transaction is already saved
    if (transactionExists)
    {
        return true;
    }

    // Open the temporary transaction history file
    std::ofstream tempFile(tempFileName);

    if (!tempFile.is_open())
    {
        return false;
    }

    // Preserve all existing transactions
    for (const std::string& record : existingRecords)
    {
        tempFile << record << '\n';
    }

    // Record the new transaction
    tempFile << transactionID << " "
        << transactionType << " "
        << amount << " "
        << balance << " "
        << dateTime << '\n';

    tempFile.close();

    // Verify that writing succeeded
    if (tempFile.fail())
    {
        return false;
    }

    // Replace the original transaction history
    std::filesystem::rename(
        tempFileName,
        fileName,
        error);

    if (error)
    {
        return false;
    }

    return true;
}
