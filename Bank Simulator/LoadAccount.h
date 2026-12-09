#pragma once
#include <string>

using namespace std;

int loadAccount(const std::string& accountNumber, int defaultBalance);
bool loadAccountBalance(
	const std::string& accountNumber,
	int& balance
);
