#include "AccountManager.h"
#include "AccountStorage.h"
#include <filesystem>
#include <stdexcept>

static std::vector<Account> initializeAccounts()
{
    std::vector<Account> accounts;

    // Check for existing customer storage
    if (std::filesystem::exists("accounts.txt"))
    {
        if (!loadCustomerAccounts(accounts))
        {
            throw std::runtime_error(
                "Unable to load customer accounts."
            );
        }

        return accounts;
    }

    // Create default accounts on first launch
    accounts =
    {
        {"123456", 4321, 2000, "Micheal",
        "Johnson", "michael@example.com"},

        {"234567", 5678, 5000, "Robert",
    "Williams", "robert@example.com"},

        {"345678", 9876, 1500, "David",
    "Smith", "david@example.com"}
    };

    // Save the initial customer accounts
    if (!saveCustomerAccounts(accounts))
    {
        throw std::runtime_error(
            "Unable to save Customer Accounts."
        );
    }

    return accounts;
}

std::vector<Account>& getAccounts()
{
    static std::vector<Account> accounts =
        initializeAccounts();

    return accounts;
}

    // Locate a customer by account number
    int findAccountIndex(const std::string& accountNumber)
    {
        const std::vector<Account>& accounts = getAccounts();
        
        // Search through customer accounts
        for (size_t i = 0; i < accounts.size(); ++i)
        {
            if (accounts[i].accountNumber == accountNumber)
            {
                return static_cast<int>(i);
            }
        }
        

        return -1; 
	}


