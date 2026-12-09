#include "TransactionReceipt.h"
#include <iostream>
#include "DateTime.h"

using namespace std;

void printReceipt(int transactionID, std::string transactionType,
	int amount, int balance, std::string dateTime)

{
	cout << "\n============== TRANSACTION RECEIPT =================\n";

	cout << "TransactionID: " << transactionID << "\n";

	cout << "Date and Time: " << dateTime << "\n";

	cout << "Transaction Type: " << transactionType << "\n";

	cout << "Amount: $ " << amount << "\n";

	cout << "New Balance: $ " << balance << "\n";

	cout << "======================================================\n";
}