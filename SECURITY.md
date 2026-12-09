# Security and limitations

Nexus Bank is an educational simulator, not a financial product. Use fictional accounts and disposable local data only.

## Current limitations
- PINs are stored as plaintext integers; demo credentials are embedded in source.
- Local account and history files can be modified by anyone with filesystem access.
- No encryption, hardened authentication, access-control boundary, database transaction isolation or multi-process locking.
- Whole-dollar integer balances and local timestamps are used.
- Journal recovery is an educational design, with corrected implementation defects and remaining verification needs documented in TESTING.md.
- Legacy persistence paths do not consistently report write failures.

Never commit real customer information, account files, transaction logs or credentials. The ignore rules protect future untracked files only; they do not remove previously committed data or history.

Report reproducible defects through GitHub Issues using fictional data and redacted logs. Do not post credentials or personal information. For sensitive findings, avoid public disclosure of the data itself.

Future work: salted password hashing, transactional database storage, automated regression tests, stronger validation and a formal threat model.
