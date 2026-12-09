#pragma once
#include <string>

// Storage the information reqiured to recover the information
struct TransferRecord
{
	std::string senderAccountNumber;
	std::string recipientAccountNumber;

	int amount = 0;

	int senderOriginalBalance = 0;
	int recipientOriginalBalance = 0;

	int senderNewBalance = 0;
	int recipientNewBalance = 0;

	// Transaction history information
	int senderTransactionID = 0;
	int recipientTransactionID = 0;

	std::string dateTime;
};

// Create a permanent transfer journal
bool saveTransferJournal(const TransferRecord& transfer);

// Retrieve an unfinished transfer
bool loadTransferJournal(TransferRecord& transfer);

// Remove a completed transfer journal
bool removeTransferJournal();

// Recover an unfinished transfer
bool recoverPendingTransfer();

// Permanently save both account balances
bool saveTransferBalances(const TransferRecord& transfer);

