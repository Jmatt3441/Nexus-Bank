#pragma once

#include <vector>
#include <string>
#include "Account.h"

std::vector<Account>& getAccounts();

int findAccountIndex(
	const std::string& accountNumber
);
