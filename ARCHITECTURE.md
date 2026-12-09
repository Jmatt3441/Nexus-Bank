# Architecture

Nexus Bank is a single-process Qt Widgets desktop application with modular C++ business logic and local text-file persistence.

| Layer | Source modules | Responsibility |
| --- | --- | --- |
| Entry point | main.cpp | Initialize accounts, attempt recovery, start Qt event loop |
| Presentation | BankWindow, LoginPage, RegistrationPage, DashboardPage | Navigation, input, feedback and receipts |
| Domain | Account, AccountManager, CreateAccount, Login | Account model, registry and authentication |
| Operations | DepositMoney, WithdrawMoney, CheckBalance, DailyWithdrawal, TransferMoney | Balance changes and business rules |
| Persistence | AccountStorage, SaveAccount, LoadAccount, SaveTransactionHistory, LoadTransactionHistory | Registry, balances and transaction records |
| Recovery | TransferStorage | Pending transfer journal and intended roll-forward recovery |
| Utilities | DateTime, TransactionReceipt | Timestamps and receipt output |

All modules are in the Bank Simulator directory. The original consoleMain remains in main.cpp; the active entry point is Qt main.

## Intended transfer flow
Validate recipient and amount → confirm → calculate on temporary account copies → persist journal → apply intended absolute balances → record outgoing and incoming transactions → remove journal → refresh UI and show receipt.

Recovery is designed to accept original or intended balances and avoid duplicate transaction IDs. The identified timestamp validation, parsing and transaction-type defects have been corrected in source; see TESTING.md for verification status. File-based storage is not a transactional database and does not guarantee power-loss durability.

## Data model
Account numbers are strings; PINs and balances are integers. Monetary values are whole dollars. The registry uses accounts.txt; account-specific balances and transaction histories use account_<number>.txt and transactions_<number>.txt. Pending transfers use transfer_journal.txt. Local timestamps are used.
