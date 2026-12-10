#include "LoadAccount.h"
#include <iostream>
#include <fstream>
#include <string>



int loadAccount(const std::string& accountNumber,
	int defaultBalance)
{
	// Create the customers unique fileName
	std::string fileName = "account_" + accountNumber + ".txt";

	// Open the file for reading
	std::ifstream accountFile(fileName);

	//If no saved file exists, use the starting balance.
	if (!accountFile.is_open())
	{
		return defaultBalance;
	}

	int savedBalance;

	// Read and validate the saved balance
	if (!(accountFile >> savedBalance) || savedBalance < 0)
	{
		return defaultBalance;
	}

	return savedBalance;

}

// Load and validate a saved account balance
bool loadAccountBalance(
	const std::string& accountNumber,
	int& balance)
{
	// Construct the account filename
	std::string filename = "account_" + accountNumber + ".txt";

	// Open the account file
	std::ifstream file(filename);

	// Verify that the file opened successfully
	if (!file.is_open())
	{
		return false;
	}

	// Store the retrieved balance temporarily
	int loadedBalance = 0;

	// Verify that the file contain a valid integer
	if (!(file >> loadedBalance))
	{
		return false;
	}

	// Reject negative account balance
	if (loadedBalance < 0)
	{
		return false;
	}

	// Skip triling whitespace
	file >> std::ws;

	// Reject unexpected additional data
	if (file.bad() || !file.eof())
	{
		return false;
	}

	// Update the balance only after validation
	balance = loadedBalance;

	return true;
}

