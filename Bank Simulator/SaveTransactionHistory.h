#pragma once
#include <string>

using namespace std;

void saveTransaction(
	const std::string accountNumber,
	int transactionID,
	std::string transactionType,
	int ammount,
	int balance,
	std::string dateTime);

// Permantly save a transaction without creating duplicates
bool saveTransactionSafely(
	const std::string& accountNumber,
	int transactionID,
	const std::string& transactionType,
	int amount,
	int balance,
	const std::string& dateTime);