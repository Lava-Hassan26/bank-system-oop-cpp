# C++ Bank Management System

A modular, object-oriented **Bank Management System** built in C++ using structured screen classes, input validation, permission flags, and file-backed persistence.

## Overview

This project organizes client banking operations, financial transactions, currency exchange, user administration, authentication, and login auditing into separated, single-responsibility classes following object-oriented design principles:

- **Screen & Navigation Layer:** Dedicated screen classes inheriting from `clsScreen` for consistent headers, access control, and menu flows.
- **Client & Account Management:** Full CRUD workflows for bank clients (`List`, `Add`, `Delete`, `Update`, `Find`) backed by `clsBankClient` and persistent storage.
- **Transactions & Transfers:** Financial operations including deposits, withdrawals, total balances overview, inter-account transfers, and transfer log auditing.
- **Currency Exchange & Conversion:** Currency management workflows (`List`, `Find`, `Update Rate`, `Currency Calculator`) backed by `clsCurrency` and `Currencies.txt`.
- **User & Access Management:** Full CRUD workflows for system users (`Add`, `Find`, `Update`, `Delete`, `List`) with granular permission flags (`clsUser::enUserPermissions`).
- **Authentication & Audit Logging:** Login verification with attempt tracking and account lock protection (`clsLoginScreen`), paired with login history recording and viewing (`clsLoginRegisterScreen`).
- **Validation & Utilities:** Centralized input validation (`clsInputValidation`) and string/domain helpers (`clsString`, `clsDate`, `clsPeriod`, `clsPerson`, `clsBankClient`, `clsCurrency`).

## Key Modules

### Client Management & Transactions
- `clsClientListScreen` — Displays formatted bank client records and handles empty-list states.
- `clsAddNewClientScreen` — Validates unique account numbers, reads client details, and persists new accounts.
- `clsDeleteClientScreen` — Looks up target clients by account number, prompts for confirmation, and removes records safely.
- `clsUpdateClientScreen` — Locates existing clients, confirms modifications, and updates saved records.
- `clsFindClientScreen` — Searches clients by account number and displays full account details.
- `clsTransactionsScreen` — Coordinates deposit, withdrawal, total balances, transfer, and transfer-log screens.
- `clsDepositScreen` & `clsWithdrawScreen` — Handles validated balance deposits and withdrawals with confirmation prompts.
- `clsTotalBalancesScreen` — Displays client balances in a formatted table along with the total system balance.
- `clsTransferScreen` & `clsTransferLogScreen` — Executes validated transfers between client accounts and displays recorded transfer history.

### Currency Exchange
- `clsCurrency` — Core currency model handling file persistence (`Currencies.txt`), serialization/deserialization, case-insensitive lookups (`FindByCode`, `FindByCountry`), rate updates, and currency conversions (`ConvertToUSD`, `ConvertToAnotherCurrency`).
- `clsCurrencyExchangeMainScreen` — Coordinates currency exchange options through an iterative menu loop.
- `clsCurrenciesListScreen` — Displays all stored currencies (country, code, name, and rate per 1 USD) in a formatted table.
- `clsFindCurrencyScreen` — Searches currencies by code or country name and displays a formatted currency details card.
- `clsUpdateCurrencyRateScreen` — Locates a currency, confirms the update, validates a positive rate, and saves the change.
- `clsCurrencyCalculatorScreen` — Converts validated amounts from a source currency to USD and to any target currency with repeat calculation support.

### User Management & Authentication
- `clsListUsersScreen` — Displays formatted user records and handles empty-list states cleanly.
- `clsAddNewUserScreen` — Captures new user details, assigns permission bitmasks, and persists new accounts.
- `clsUpdateUserScreen` — Locates existing users, confirms updates, and saves modified records.
- `clsDeleteUserScreen` — Looks up target users, prompts for confirmation, and removes records safely.
- `clsFindUserScreen` — Searches users by username and displays full user details.
- `clsManageUsersScreen` — Coordinates user management actions through an iterative menu loop.
- `clsLoginScreen` — Authenticates credentials, enforces maximum login attempts, and registers successful sessions.
- `clsLoginRegisterScreen` — Displays recorded login timestamps, usernames, passwords, and permission values.

## Project Structure

```text
├── Screens/
│   ├── Client/
│   │   ├── clsClientListScreen.h
│   │   ├── clsAddNewClientScreen.h
│   │   ├── clsDeleteClientScreen.h
│   │   ├── clsUpdateClientScreen.h
│   │   └── clsFindClientScreen.h
│   ├── Transactions/
│   │   ├── clsTransactionsScreen.h
│   │   ├── clsDepositScreen.h
│   │   ├── clsWithdrawScreen.h
│   │   ├── clsTotalBalancesScreen.h
│   │   ├── clsTransferScreen.h
│   │   └── clsTransferLogScreen.h
│   ├── Currency/
│   │   ├── clsCurrencyExchangeMainScreen.h
│   │   ├── clsCurrenciesListScreen.h
│   │   ├── clsFindCurrencyScreen.h
│   │   ├── clsUpdateCurrencyRateScreen.h
│   │   └── clsCurrencyCalculatorScreen.h
│   ├── User/
│   │   ├── clsManageUsersScreen.h
│   │   ├── clsListUsersScreen.h
│   │   ├── clsAddNewUserScreen.h
│   │   ├── clsUpdateUserScreen.h
│   │   ├── clsDeleteUserScreen.h
│   │   ├── clsFindUserScreen.h
│   │   └── clsLoginRegisterScreen.h
│   ├── clsScreen.h
│   ├── clsMainScreen.h
│   └── clsLoginScreen.h
├── Core/
│   ├── clsPerson.h
│   ├── clsBankClient.h
│   ├── clsCurrency.h
│   ├── clsUser.h
│   ├── clsDate.h
│   ├── clsPeriod.h
│   ├── clsString.h
│   ├── clsInputValidation.h
│   └── Global.h
└── main.cpp