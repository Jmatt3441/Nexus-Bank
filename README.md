# Nexus Bank

A Windows desktop banking simulator written in C++17 with Qt Widgets. Built as a software development portfolio project to explore graphical interfaces, account management, transaction validation and persistent storage.

**Version:** 1.0.0 development snapshot | **Platform:** Windows x64 | **Status:** Educational prototype; successful transfer demonstrated locally.

## Features
- Customer registration, six-digit account numbers and PIN authentication.
- Account dashboard, deposits, withdrawals, balances and transaction history.
- Withdrawal limits: $1,000 per transaction and $2,000 per day.
- Account-to-account transfer interface, confirmation and receipt design.
- Local file persistence and journal-based transfer recovery design.

## Technology
C++17, Qt Widgets (Core, GUI, Widgets), Visual Studio 2022, MSVC v143, Windows SDK, Git.

## Getting started
Install Visual Studio 2022 with Desktop development with C++, Qt 6.8.3 for MSVC x64 and Qt Visual Studio Tools. Open `Bank Simulator.sln`, select x64, configure the Qt installation and build. See [BUILD.md](BUILD.md) for details.

On a clean first launch, the application creates fictional demonstration accounts. Use only test data. See [TESTING.md](TESTING.md) for verification status.

## Application screenshots

### Banking dashboard
Manage balances, deposits, withdrawals and transfers, with color-coded transaction history.

![Nexus Bank dashboard](dashboard.webp)

### Login and registration

| Secure-entry interface (demo PIN) | Customer registration |
| --- | --- |
| ![Login](login.webp) | ![Registration](registration.webp) |

### Account-to-account transfer workflow

| Enter transfer details | Review and confirm |
| --- | --- |
| ![Transfer dialog](transfer.webp) | ![Transfer confirmation](transfer-confirmation.webp) |

### Completed transfer receipt

![Successful transfer receipt](transfer-receipt.webp)

The receipt demonstrates a successful $200 transfer using fictional demonstration accounts.

## Documentation
- [Build guide](BUILD.md)
- [Architecture](ARCHITECTURE.md)
- [Testing and known issues](TESTING.md)
- [Security and limitations](SECURITY.md)
- [Changelog](CHANGELOG.md)

## Author
James Matthews — software development portfolio.

## Disclaimer
This is not a real banking service. It does not process real money or provide production-grade security. No license has been selected; public visibility does not grant unrestricted reuse.
