#pragma once

#include <vector>
#include "Account.h"

bool saveCustomerAccounts(
	const std::vector<Account>& accounts
);

bool loadCustomerAccounts(
	std::vector<Account>& accounts);
