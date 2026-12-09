#include <iostream>
#include "DepositMoney.h"

using namespace std;

void depositMoney(int& balance, int amount)
{
	balance = balance + amount;

	cout << "Successfully deposited: $" << amount << "\n";
}