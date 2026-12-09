#pragma once
#include <string>
#include <vector>

using namespace std;

int calculateDailyWithdrawals(
	const std::vector<int>& transactionHistory,
	const std::vector<std::string>& dateTimeHistory);

// Overloaded daily withdrawal function
int calculateDailyWithdrawals(
	const std::vector<int>& transactionHistory,
	const std::vector<std::string>& dateTimeHistory,
	const std::vector<std::string>& transactionTypeHistory);
