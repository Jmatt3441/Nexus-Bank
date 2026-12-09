# Changelog

## 1.0.0 — 2026-12-09

Initial published educational development snapshot.

### Added
- Qt Widgets login, registration and banking dashboard.
- Multi-account model, deposits, withdrawals and daily withdrawal limits.
- Persistent account registry, balance files and transaction history.
- Transfer interface, receipt design and journal-based recovery implementation.
- Portfolio documentation and build instructions.

### Fixed
- Transfer timestamp validation, journal timestamp extraction, positive transaction IDs and incoming transaction-type casing.
- Author demonstrated a successful $200 transfer after the fixes.

### Verification
Full regression and interrupted-transfer recovery testing on the corrected snapshot remain unverified. See TESTING.md.

### Future improvements
Automated tests, reliable transactional storage, stronger credential protection and distributable Windows packaging.
