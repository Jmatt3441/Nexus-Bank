 #pragma once

#include <vector>
#include <string>
#include "Account.h"

// Generate a unique account number
std::string generateAccountNumber(
	const std::vector<Account>& accounts
);

// Create a console bank account
void createAccount(std::vector<Account>& accounts);
