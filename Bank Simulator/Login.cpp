#include "Login.h"
#include <iostream>
#include <string>
#ifdef _WIN32
#include <conio.h>
#endif

int login(const std::vector<Account>& accounts)
{
	const int maxAttempts = 3;
	int attempts = 0;

	while (attempts < maxAttempts)
	{
		std::string accountNumber;
		std::string pin;

		std::cout << "\n===== BANKING LOGIN =====\n";

		std::cout << "Enter account number: ";

		std::getline(std::cin, accountNumber);

		std::cout << "Enter PIN: ";

#ifdef _WIN32
		char ch;

		//Mask PIN input
		while ((ch = _getch()) != '\r')
		{
			// Handle backspace
			if (ch == '\b')
			{
				if (!pin.empty())
				{
					pin.pop_back();

					std::cout << "\b \b";
				}
			}

			// Account up to for digits
			else if (ch >= '0' && ch <= '9' && pin.length() < 4)
			{
				pin += ch;
				std::cout << "*";
			}
		}

#else
		std::getline(std::cin, pin);
#endif
		std::cout << "\n";

		//Search all customer accounts
		for (size_t i = 0; i < accounts.size(); i++)
		{
			if (accounts[i].accountNumber == accountNumber &&
				std::to_string(accounts[i].pin) == pin)

			{
				std::cout << "Login Successful!\n";

				return static_cast<int>(i);
			}
		}

		attempts++;

		std::cout << "Invalid account number or PIN.\n";

		std::cout << "Attempts remaining: "
			<< maxAttempts - attempts << "\n";
	}

std::cout << "Maximum Login Attempts Exceeded.\n";

return -1;
}

int authenticateAccount(
	const std::vector<Account>& accounts,
	const std::string& accountNumber,
	const std::string& pin)

{
	// Search through all registered accounts
	for (size_t i = 0; i < accounts.size(); i++)
	{
		// Check the account number and PIN
		if (accounts[i].accountNumber == accountNumber &&
			std::to_string(accounts[i].pin) == pin)
		{
			// Return the authenticated account index
			return static_cast<int>(i);
		}
	}

	// Authentication failed
	return -1;
}