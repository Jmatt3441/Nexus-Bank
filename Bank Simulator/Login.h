#pragma once
#include <vector>
#include "Account.h"
#include <string>

int login(
	const std::vector<Account>& accounts);

int authenticateAccount(
	const std::vector<Account>& accounts,
	const std::string& accountNumber,
	const std::string& pin
);