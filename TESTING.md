# Testing

The author reported completing a 48-case manual test plan during development. This is not an independently reproduced result for the published commit. No automated test suite or CI run has been verified.

| Area | Planned cases |
| --- | ---: |
| Authentication | 6 |
| Registration | 6 |
| Deposits | 6 |
| Withdrawals | 6 |
| Transfers | 10 |
| Storage and recovery | 7 |
| GUI | 7 |
| Total | 48 |

## Regression checklist
Use a fresh disposable working directory and fictional accounts.
- Verify correct and incorrect PINs, attempt limits, logout and registration.
- Reject invalid, zero, negative and overflowing amounts; check balance persistence.
- Verify $1,000 single-withdrawal and $2,000 daily limits.
- Test self-transfer, unknown recipient, insufficient funds, cancellation, both balances, both histories and receipt.
- Test restart with a valid pending journal, partial updates, duplicate IDs and malformed storage. Verify failed recovery blocks banking operations.
- Recheck duplicate account registry records and GUI navigation.

## Corrected defects and verification
Static review of TransferStorage.cpp identified three defects, now corrected in the repository:
1. saveTransferBalances rejects ordinary nonempty timestamps because its find_first_not_of("\\r\\n") condition is reversed.
2. loadTransferJournal checks dateTime before reading it from the stream, causing valid journals to be rejected; it also permits zero transaction IDs.
3. Recovery writes "TransferIN", but saveTransactionSafely accepts "TransferIn".

The author supplied a successful $200 transfer receipt (transaction 11), showing a sender balance change from $6,100 to $5,900 on December 9, 2026. Recipient balance, both histories, restart persistence and interrupted-transfer recovery still require explicit verification on the corrected version. Deposit/withdrawal persistence also uses legacy save routines with limited error reporting. Do not test with real financial information.
