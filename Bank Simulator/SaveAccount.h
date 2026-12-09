#pragma once
#include <string>

void saveAccount(const std::string& accountNumber, int balance);

// Save and verify an account balance
bool saveAccountBalance(
	const std::string& accountNumber,
	int balance);
