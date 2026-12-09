#include "SaveAccount.h"
#include <fstream>
#include <string>
#include <filesystem>

using namespace std;

void saveAccount(const std::string& accountNumber, int balance)
{
	//Create a unique filename for each customer
	std::string fileName = "account_" + accountNumber + ".txt";

	//Open the customer account file
	std::ofstream accountFile(fileName);

	//Check that the file opened successfully
	if (accountFile.is_open())
	{

		//Save the customer current balance
		accountFile << balance;

		// Close the file
		accountFile.close();
	}
}

// Safely save an account balance
bool saveAccountBalance(
	const std::string& accountNumber,
	int balance)
{
	// Validate the account number
	if (accountNumber.length() != 6 ||
		accountNumber.find_first_not_of("0123456789")
		!= std::string::npos)
	{
		return false;
	}

	// Reject negative balance
	if (balance < 0)
	{
		return false;
	}

	// Construct the account filename
	std::string filename =
		"account_" + accountNumber + ".txt";

	// Construct a temporary filename
	std::string tempFilename =
		"account_" + accountNumber + ".tmp";

	// Open the temporary file
	std::ofstream file(tempFilename);

	// Verify that the file opened successfully
	if (!file.is_open())
	{
		return false;
	}

	// Write the account balance 
	file << balance << '\n';

	// Close the temporary file
	file.close();

	// Check whether writing succeeded
	if (file.fail())
	{
		return false;
	}

	// Store filesystem error information
	std::error_code error;

	// Replace the original file
	std::filesystem::rename(
		tempFilename,
		filename,
		error);

	// Verify that the replacement succeeded
	if (error)
	{
		return false;
	}

	return true;
}