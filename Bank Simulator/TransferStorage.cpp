#include "TransferStorage.h"
#include "SaveAccount.h"
#include "LoadAccount.h"
#include "AccountManager.h"
#include "SaveTransactionHistory.h"

#include <fstream>
#include <filesystem>
#include <string>
#include <limits>

// Save a pending trnsfer to permanent storage
bool saveTransferJournal(const TransferRecord& transfer)
{
	const std::string filename = "transfer_journal.txt";

	const std::string tempFilename = "transfer_journal.tmp";

	std::error_code error;

	// Prevent overwriting an infinished transfer
	bool journalExists =
		std::filesystem::exists(filename, error);

	if (error || journalExists)
	{
		return false;
	}

	// Open the temporary journal file
	std::ofstream file(tempFilename);

	if (!file.is_open())
	{
		return false;
	}

	// Record the transfer information
	file << transfer.senderAccountNumber << '\n'
		<< transfer.recipientAccountNumber << '\n'
		<< transfer.amount << '\n'
		<< transfer.senderOriginalBalance << '\n'
		<< transfer.recipientOriginalBalance << '\n'
		<< transfer.senderNewBalance << '\n'
		<< transfer.recipientNewBalance << '\n'
		<< transfer.senderTransactionID << '\n'
		<< transfer.recipientTransactionID << '\n'
		<< transfer.dateTime << '\n';

	// Close the temporary file
	file.close();

	// Verify what writing succeeded
	if (file.fail())
	{
		return false;
	}

	// Rename the temporary file
	std::filesystem::rename(
		tempFilename,
		filename,
		error
	);

	// Verify tht renaming succeeded
	if (error)
	{
		return false;
	}

	return true;
}

// Load an unfinished tranfer from permanet storage
bool loadTransferJournal(TransferRecord& transfer)
{
	//Open the existing journal file
	std::ifstream file("transfer_journal.txt");

	if (!file.is_open())
	{
		return false;
	}

	// Create a temporary transfer record
	TransferRecord loadedTransfer{};

	// Retrieve the saved transfer information
	if (!(file >> loadedTransfer.senderAccountNumber
		>> loadedTransfer.recipientAccountNumber
		>> loadedTransfer.amount
		>> loadedTransfer.senderOriginalBalance
		>> loadedTransfer.recipientOriginalBalance
		>> loadedTransfer.senderNewBalance
		>> loadedTransfer.recipientNewBalance
		>> loadedTransfer.senderTransactionID
		>> loadedTransfer.recipientTransactionID))

	{
		return false;
	}

	// Retrieve the complete transaction timestamp
	if (!std::getline(file >> std::ws, loadedTransfer.dateTime))
	{
		return false;
	}

	// Validate the transaction history information
	if (loadedTransfer.senderTransactionID <= 0 ||
		loadedTransfer.recipientTransactionID <= 0 ||
		loadedTransfer.dateTime.find_first_not_of(" \t\r\n") == std::string::npos ||
		loadedTransfer.dateTime.find_first_of("\r\n") != std::string::npos)
	{
		return false;
	}

	// Reject unexpected additional information
	file >> std::ws;

	if (file.bad() || !file.eof())
	{
		return false;
	}

	// Validate the senders account number
	if (loadedTransfer.senderAccountNumber.length() != 6 ||
		loadedTransfer.senderAccountNumber.find_first_not_of(
			"0123456789") != std::string::npos)
	{
		return false;
	}

	// Validate the recipients account number
	if (loadedTransfer.recipientAccountNumber.length() != 6 ||
		loadedTransfer.recipientAccountNumber.find_first_not_of(
			"0123456789") != std::string::npos)
	{
		return false;
	}

	// Prevent transfer to the same account
	if (loadedTransfer.senderAccountNumber ==
		loadedTransfer.recipientAccountNumber)
	{
		return false;
	}

	// Reject invalid amount and balances
	if (loadedTransfer.amount <= 0 ||
		loadedTransfer.senderOriginalBalance < 0 ||
		loadedTransfer.recipientOriginalBalance < 0 ||
		loadedTransfer.senderNewBalance < 0 ||
		loadedTransfer.recipientNewBalance < 0)
	{
		return false;
	}

	// Verify sufficient funds
	if (loadedTransfer.amount >
		loadedTransfer.senderOriginalBalance)
	{
		return false;
	}

	// Prevent integer overflow
	if (loadedTransfer.amount >
		std::numeric_limits<int>::max() -
		loadedTransfer.recipientOriginalBalance)
	{
		return false;
	}

	//Verify the sender calculate balance
	if (loadedTransfer.senderNewBalance !=
		loadedTransfer.senderOriginalBalance -
		loadedTransfer.amount)
	{
		return false;
	}

	// Verify the recipients calculated balance 
	if (loadedTransfer.recipientNewBalance !=
		loadedTransfer.recipientOriginalBalance +
		loadedTransfer.amount)
	{
		return false;
	}

	// Return the validated transfer information
	transfer = loadedTransfer;

	return true;
}

// Remove the completed transfer journal
bool removeTransferJournal()
{
	const std::string filename = "transfer_journal.txt";

	std::error_code error;

	bool removed =
		std::filesystem::remove(filename, error);

	if (error || !removed)
	{
		return false;
	}

	return true;
}

// Recover an interrupted tranfer
bool recoverPendingTransfer()
{
	std::error_code error;

	// Check whether a pending journal exists
	bool journalExists =
		std::filesystem::exists(
			"transfer_journal.txt",
			error
		);

	if (error)
	{
		return false;
	}

	// No pending transfer requires recovery
	if (!journalExists)
	{
		return true;
	}

	// Retrieve the pending transfer
	TransferRecord transfer{};

	if (!loadTransferJournal(transfer))
	{
		return false;
	}

	// Verify that both customer accounts exist
	if (findAccountIndex(transfer.senderAccountNumber) == -1 ||
		findAccountIndex(transfer.recipientAccountNumber) == -1)
	{
		return false;
	}

	// Retrieve the current saved balances
	int senderBalance = 0;
	int recipientBalance = 0;

	if (!loadAccountBalance(
		transfer.senderAccountNumber,
		senderBalance))

	{
		return false;
	}

	if (!loadAccountBalance(
		transfer.recipientAccountNumber,
		recipientBalance))
	{
		return false;
	}

	// Verify the sender's recovery state
	if (senderBalance != transfer.senderOriginalBalance &&
		senderBalance != transfer.senderNewBalance)
	{
		return false;
	}

	// Verify the recipient's recovery state
	if (recipientBalance != transfer.recipientOriginalBalance &&
		recipientBalance != transfer.recipientNewBalance)
	{
		return false;
	}

	// Save the sender's intended final balance
	if (senderBalance != transfer.senderNewBalance)
	{
		if (!saveAccountBalance(
			transfer.senderAccountNumber,
			transfer.senderNewBalance))
		{
			return false;
		}
	}

	// Save the recipient's intended final balance
	if (recipientBalance != transfer.recipientNewBalance)
	{
		if (!saveAccountBalance(
			transfer.recipientAccountNumber,
			transfer.recipientNewBalance))
		{
			return false;
		}
	}

	// Verify both final balances
	if (!loadAccountBalance(
		transfer.senderAccountNumber,
		senderBalance) ||
		!loadAccountBalance(
			transfer.recipientAccountNumber,
			recipientBalance))
	{
		return false;
	}

	if (senderBalance != transfer.senderNewBalance ||
		recipientBalance != transfer.recipientNewBalance)
	{
		return false;
	}

	// Permanently record the senders outgoing transfer
	if (!saveTransactionSafely(
		transfer.senderAccountNumber,
		transfer.senderTransactionID,
		"TransferOut",
		transfer.amount,
		transfer.senderNewBalance,
		transfer.dateTime))
	{
		return false;
	}

	// Permanently record the recipient's incoming transfer
	if (!saveTransactionSafely(
		transfer.recipientAccountNumber,
		transfer.recipientTransactionID,
		"TransferIn",
		transfer.amount,
		transfer.recipientNewBalance,
		transfer.dateTime))
	{
		return false;
	}

	// Remove the successfully completed jounal
	return removeTransferJournal();
}

// Permanently save both account balances
bool saveTransferBalances(const TransferRecord& transfer)
{
	if (transfer.senderAccountNumber.length() != 6 ||
		transfer.senderAccountNumber.find_first_not_of(
			"0123456789") != std::string::npos ||
		transfer.recipientAccountNumber.length() != 6 ||
		transfer.recipientAccountNumber.find_first_not_of(
			"0123456789") != std::string::npos)
	{
		return false;
	}


	// Prevent transfer to othe same account
	if (transfer.senderAccountNumber ==
		transfer.recipientAccountNumber)
	{
		return false;
	}

	// Validate the transfer amount and original balances
	if (transfer.amount <= 0 ||
		transfer.senderOriginalBalance < 0 ||
		transfer.recipientOriginalBalance < 0)
	{
		return false;
	}

	// Verify sufficient funds
	if (transfer.amount > transfer.senderOriginalBalance)
	{
		return false;
	}

	// Prevent integer overflow
	if (transfer.amount >
		std::numeric_limits<int>::max() -
		transfer.recipientOriginalBalance)
	{
		return false;
	}

	// Verify the proposed new balances
	if (transfer.senderNewBalance !=
		transfer.senderOriginalBalance - transfer.amount ||
		transfer.recipientNewBalance !=
		transfer.recipientOriginalBalance + transfer.amount)
	{
		return false;
	}

	// Verify that both accounts exist
	if (findAccountIndex(transfer.senderAccountNumber) == -1 ||
		findAccountIndex(transfer.recipientAccountNumber) == -1)
	{
		return false;
	}

	// Retrieve the current saved balances
	int senderBalance = 0;
	int recipientBalance = 0;

	if (!loadAccountBalance(
		transfer.senderAccountNumber,
		senderBalance) ||
		!loadAccountBalance(
			transfer.recipientAccountNumber,
			recipientBalance))
	{
		return false;
	}

	// Ensure the saved balances have not changed
	if (senderBalance != transfer.senderOriginalBalance ||
		recipientBalance != transfer.recipientOriginalBalance)
	{
		return false;
	}

	// Validate the transaction history information
	if (transfer.senderTransactionID <= 0 ||
		transfer.recipientTransactionID <= 0 ||
		transfer.dateTime.find_first_not_of(" \t\r\n") == std::string::npos ||
		transfer.dateTime.find_first_of("\r\n") != std::string::npos)
	{
		return false;
	}

	// Create the permanent transfer journal
	if (!saveTransferJournal(transfer))
	{
		return false;
	}

	// Apply and verify the intended balance changes
	return recoverPendingTransfer();
}