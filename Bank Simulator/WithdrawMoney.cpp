#include <iostream>
#include "WithdrawMoney.h"

using namespace std;

void withdrawMoney(int& balance, int amount)
{
	balance = balance - amount;

	cout << "Successfully withdrew: $" << amount << "\n";
}