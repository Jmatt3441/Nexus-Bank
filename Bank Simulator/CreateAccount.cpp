#include "CreateAccount.h"

#include <iostream>
#include <string>
#include <random>
#include <filesystem>



std::string generateAccountNumber(
	const std::vector<Account>& accounts)
{
	std::random_device rd;
	std::mt19937 generator(rd());

	std::uniform_int_distribution<int> distribution(
		100000, 999999);

	std::string accountNumber;
	bool duplicate;

	do
	{
		duplicate = false;

		accountNumber = std::to_string(
			distribution(generator));

		for (const Account& account : accounts)
		{
			if (account.accountNumber == accountNumber)
			{
				duplicate = true;
				break;
			}
		}

		// Check for existing customer files
		if (std::filesystem::exists(
			"transactions_" + accountNumber + ".txt"))
		{
			duplicate = true;
		}
	} while (duplicate);
	
	return accountNumber;
}

void createAccount(std::vector<Account>& accounts)
{
	std::cout << "\n=========================================\n";
	std::cout << "         CREATE NEW ACCOUNTS                \n";
	std::cout << "============================================\n";

	Account newAccount{};

	// Generate a unique account number.
	newAccount.accountNumber = generateAccountNumber(accounts);

	// Initialize account balance
	newAccount.balance = 0;

	// Display the generated account number
	std::cout << "Your new account number: "
		<< newAccount.accountNumber << "\n";

}