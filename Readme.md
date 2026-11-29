# C++ Bank Management System

A modular, object-oriented **Bank Management System** built in C++ using structured screen classes, input validation, permission flags, and file-backed persistence.

## Overview

This project organizes banking operations, user administration, authentication, and login auditing into separated, single-responsibility classes following object-oriented design principles:

- **Screen & Navigation Layer:** Dedicated screen classes inheriting from `clsScreen` for consistent headers, access control, and menu flows.
- **User & Access Management:** Full CRUD workflows for system users (`Add`, `Find`, `Update`, `Delete`, `List`) with granular permission flags (`clsUser::enUserPermissions`).
- **Authentication & Audit Logging:** Login verification with attempt tracking and account lock protection (`clsLoginScreen`), paired with login history recording and viewing (`clsLoginRegisterScreen`).
- **Validation & Utilities:** Centralized input validation (`clsInputValidation`) and string/domain helpers (`clsString`, `clsDate`, `clsPeriod`, `clsPerson`, `clsBankClient`).

## Key Modules Reviewed & Refactored

- `clsListUsersScreen` — Displays formatted user records and handles empty-list states cleanly.
- `clsAddNewUserScreen` — Captures new user details, assigns permission bitmasks, and persists new accounts.
- `clsUpdateUserScreen` — Locates existing users, confirms updates, and saves modified records.
- `clsDeleteUserScreen` — Looks up target users, prompts for confirmation, and removes records safely.
- `clsFindUserScreen` — Searches users by username and displays full user details.
- `clsManageUsersScreen` — Coordinates user management actions through an iterative menu loop.
- `clsLoginScreen` — Authenticates credentials, enforces maximum login attempts, and registers successful sessions.
- `clsLoginRegisterScreen` — Displays recorded login timestamps, usernames, passwords, and permission values.

## Project Structure (Example)

```text
├── Screens/
│   ├── clsScreen.h
│   ├── clsMainScreen.h
│   ├── clsManageUsersScreen.h
│   ├── clsListUsersScreen.h
│   ├── clsAddNewUserScreen.h
│   ├── clsUpdateUserScreen.h
│   ├── clsDeleteUserScreen.h
│   ├── clsFindUserScreen.h
│   ├── clsLoginScreen.h
│   └── clsLoginRegisterScreen.h
├── Core/
│   ├── clsPerson.h
│   ├── clsUser.h
│   ├── clsBankClient.h
│   ├── clsDate.h
│   ├── clsPeriod.h
│   ├── clsString.h
│   ├── clsInputValidation.h
│   └── Global.h
└── main.cpp