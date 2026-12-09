#pragma once

#include <string>
#include <vector>

// Original function
void loadTransactionHistory(
    const std::string& accountNumber,
    std::vector<int>& transactionHistory,
    std::vector<int>& balanceHistory,
    std::vector<std::string>& dateTimeHistory,
    int& transactionCount
);

// Overloaded function
void loadTransactionHistory(
    const std::string& accountNumber,
    std::vector<int>& transactionHistory,
    std::vector<int>& balanceHistory,
    std::vector<std::string>& dateTimeHistory,
    std::vector<std::string>& transactionTypeHistory,
    int& transactionCount
);