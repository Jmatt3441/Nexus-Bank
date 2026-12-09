#include "AccountStorage.h"
#include <fstream>
#include <iomanip>
#include <string>
#include <filesystem>
#include <sstream>


bool saveCustomerAccounts(
	const std::vector<Account>& accounts)
{
	std::ofstream file("accounts.tmp");

	if (!file.is_open())
	{
		return false;
	}

	// Loop through every customer account
	for (const Account& account : accounts)
	{
		file << std::quoted(account.accountNumber) << " "
			<< account.pin << " "
			<< account.balance << " "
			<< std::quoted(account.firstName) << " "
			<< std::quoted(account.lastName) << " "
			<< std::quoted(account.email) << "\n";
	}

	// Close the temporary file
	file.close();

	// Verify that writing was successful
	if (file.fail())
	{
		return false;
	}

	// Replace the customer storage file
	std::error_code error;

	std::filesystem::rename(
		"accounts.tmp",
		"accounts.txt",
		error
	);

	// Return whether the replacement succeeded
	return !error;
}

// Load all registration customer accounts
bool loadCustomerAccounts(
	std::vector<Account>& accounts)
{
	std::ifstream file("accounts.txt");

	if (!file.is_open())
	{
		return false;
	}

	// Temeporarily store loaded customer accounts
	std::vector<Account> loadedAccounts;

	// Store each line read from the file
	std::string line;

	// Read the file one line at a time
	while (std::getline(file, line))
	{
		std::istringstream record(line);

		Account account{};

		// Extract customer information
		if (!(record >> std::quoted(account.accountNumber)
			>> account.pin
			>> account.balance
			>> std::quoted(account.firstName)
			>> std::quoted(account.lastName)
			>> std::quoted(account.email)))
		{
			return false;
		}

		// Reject invalid customer records
		if (account.accountNumber.length() != 6 ||
			account.accountNumber.find_first_not_of(
				"0123456789") != std::string::npos ||
			account.pin < 1000 ||
			account.pin > 9999 ||
			account.balance < 0)
		{
			return false;
		}

		// Check for duplicate account numbers
		for (const Account& existing : loadedAccounts)
		{
			if (existing.accountNumber == account.accountNumber)
			{
				return false;
			}
		}

		// Add the cusotmer to the temporary vector 
		loadedAccounts.push_back(account);
	}

	// Check for file-reading errors
	if (file.bad() || !file.eof())
	{
		return false;
	}

	// Reject an empty customer file
	if (loadedAccounts.empty())
	{
		return false;
	}

	// Replace the original customer accounts
	accounts = loadedAccounts;

	return true;
}
