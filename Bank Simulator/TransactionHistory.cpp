
#include <iostream>
#include <vector>
#include "TransactionHistory.h"
#include <string>

using namespace std;

void displayTransactionHistory(
    const vector<int>& transactionHistory,
    const vector<int>& balanceHistory,
    const vector<string>& dateTimeHistory)
{
    cout << "\n==== TRANSACTION HISTORY ====\n";

    if (transactionHistory.empty())
    {
        cout << "No transactions found.\n";
        return;
    }

    for (size_t i = 0; i < transactionHistory.size(); i++)
    {
        cout << "\nTransaction #" << i + 1 << "\n";

        if (transactionHistory[i] < 0)
        {
            cout << "Type: Withdrawal\n";
            cout << "Amount: $" << -transactionHistory[i] << "\n";
        }
        else
        {
            cout << "Type: Deposit\n";
            cout << "Amount: $" << transactionHistory[i] << "\n";
        }

        cout << "Balance: $" << balanceHistory[i] << "\n";

        if (i < dateTimeHistory.size() && !dateTimeHistory[i].empty())
        {
            cout << "Date and Time:" << dateTimeHistory[i] << "\n";
        }
        else
        {
            cout << "Date and Time: Not available\n";
        }
    }

    cout << "\n==========================================================\n";
}
