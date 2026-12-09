#include "DailyWithdrawal.h"
#include "DateTime.h"
#include <string>
#include <vector>
#include <limits>

using namespace std;

int calculateDailyWithdrawals(
	const vector<int>& transactionHistory,
	const vector<string>& dateTimeHistory)
{
	int totalWithdrawn = 0;

	//Get today's date: MM/DD/YYYY
	string today = getDateTime().substr(0, 10);

	for (size_t i = 0; i < transactionHistory.size() &&
		i < dateTimeHistory.size(); i++)
	{
		string saveDateTime = dateTimeHistory[i];

		//Remove the leading space, if present
		size_t start = saveDateTime.find_first_not_of(' ');

		if (start == string::npos)
		{
			continue;
		}

		string transactionDate = saveDateTime.substr(start, 10);

		//Count withdrawals made today
		if (transactionDate == today &&
			transactionHistory[i] < 0)
		{
			totalWithdrawn += -transactionHistory[i];
		}
	}
	return totalWithdrawn;
}

// Calculate daily withdrawals with transaction type history
int calculateDailyWithdrawals(
	const std::vector<int>& transactionHistory,
	const std::vector<std::string>& dateTimeHistory,
	const std::vector<std::string>& transactionTypeHistory)
{
	long long totalWithdrawn = 0;

	// Get today's date: MM/DD/YYYY
	std::string today = getDateTime().substr(0, 10);

	// Examine each transaction
	for (size_t i = 0;
		i < transactionHistory.size() &&
		i < dateTimeHistory.size() &&
		i < transactionTypeHistory.size();
		i++)
	{
		// Ignore transactions that are not withdrawals
		if (transactionTypeHistory[i] != "Withdrawal")
		{
			continue;
		}

		// Retrieve the saved date and time
		std::string saveDateTime = dateTimeHistory[i];

		// Remove leading whitespace
		size_t start =
			saveDateTime.find_first_not_of(" \t");

		if (start == std::string::npos)
		{
			continue;
		}

		// Extract the transaction date
		std::string transactionDate =
			saveDateTime.substr(start, 10);

		// Count withdrawals made today
		if (transactionDate == today &&
			transactionHistory[i] < 0)
		{
			totalWithdrawn += -static_cast<long long>(transactionHistory[i]);

			// Prevent integer overflow
			if (totalWithdrawn >=
				std::numeric_limits<int>::max())
			{
				totalWithdrawn = std::numeric_limits<int>::max();
				break;
			}
		}
	}
	return static_cast<int>(totalWithdrawn);
}