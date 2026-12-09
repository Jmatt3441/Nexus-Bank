#include "TransferMoney.h"

#include <limits>

bool transferMoney(
	Account& sender,
	Account& recipient,
	int amount)

{
	// Reject invalid transfer amounts
	if (amount <= 0)
	{
		return false;
	}

	// Prevent transfer to the same account
	if (sender.accountNumber == recipient.accountNumber)
	{
		return false;
	}

	// Reject Invalid account balance
	if (sender.balance < 0 || recipient.balance < 0)
	{
		return false;
	}

	// Check if the sender has sufficient funds
	if (amount > sender.balance)
	{
		return false;
	}

	// Prevent integer overflow
	if (amount > std::numeric_limits<int>::max() - recipient.balance)
	{
		return false;
	}

	// Deduct money from the sender's account
	sender.balance -= amount;

	// Add money to the recipient's account
	recipient.balance += amount;

	return true;

}
