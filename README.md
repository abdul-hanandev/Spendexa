# Spendexa (C++) — Personal Finance Console App

### Original academic data structures project

The predecessor to Spendexa-Web, a separate full-stack React, TypeScript and PostgreSQL rebuild whose source is private. [Web demo (sign-in required)](https://spendexa-web.vercel.app/).

[![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)](https://isocpp.org/)
[![OOP](https://img.shields.io/badge/Paradigm-OOP-blue?style=for-the-badge)](#)
[![Status](https://img.shields.io/badge/Status-Completed-success?style=for-the-badge)](#)
[![License](https://img.shields.io/badge/License-Academic-lightgrey?style=for-the-badge)](#)

---

## 📖 Overview

**Spendexa** is a console-based C++ personal finance management system built as a semester project for **CMP-210 (Data Structures & Algorithms)**. It demonstrates the practical application of **five mandatory data structures** within a real-world financial technology context — illustrating average-case O(log n) account lookup with a reasonably balanced binary search tree and average-case O(1) hash-table lookup under suitable load and distribution. These are theoretical complexities, not measured benchmarks.

The application demonstrates account workflows, portfolio tracking, budgets, goals and CSV reporting within an object-oriented design.

> Academic prototype only. Use fictional data; it is not designed for storing sensitive financial records.

---

## ✨ Key Highlights

| | |
|---|---|
| 🌳 | **5 mandatory data structures** with full complexity justification |
| 🏗️ | **19-class OOP architecture** — encapsulation, abstraction, composition |
| 💾 | **Persistent storage** across 6 CSV file types |
| 🔐 | **Academic authentication workflows** — hash-table lookup, account lockout, DOB-based recovery |
| 📊 | **Cross-module reporting** — aggregated net worth, income/expense, investments & loans |

---

## 🧠 Data Structures & Justification

Five distinct data structures, each chosen for a specific operational requirement:

| # | Data Structure | Implementation | Use Case | Time Complexity | Space |
|---|---|---|---|---|---|
| 1 | **Binary Search Tree** | `AccountBST` | Account storage & retrieval by ID | O(log n) avg | O(n) |
| 2 | **Hash Table (Separate Chaining)** | `AuthManager` | User authentication by email | O(1) avg | O(n) |
| 3 | **Singly Linked List** | `BudgetList` | Dynamic budget storage | O(1) insertion | O(n) |
| 4 | **Static Arrays** | `Account` class | Fixed-size transactions / investments / loans | O(1) access | O(n) |
| 5 | **Implicit Stack** | BST recursion | Tree traversal via call stack | O(n) traverse | O(h) |

<details>
<summary><strong>🔍 Click to expand: Algorithm Deep-Dive</strong></summary>

**Hashing — DJB2 Algorithm**
```cpp
int AuthManager::hashEmail(const string& email) const {
    unsigned long h = 5381;
    for (char c : email)
        h = ((h << 5) + h) + c;   // bit-shift hashing
    return h % SIZE;              // SIZE = 1000 buckets
}
```
DJB2 is used for hash-table key lookup. It is not a cryptographic password-hashing algorithm.

**BST Insertion (Recursive)**
```cpp
Account* AccountBST::insertRec(Account* node, Account* acc) {
    if (!node) return acc;
    if (acc->getAccountID() < node->getAccountID())
        node->leftChild = insertRec(node->leftChild, acc);
    else
        node->rightChild = insertRec(node->rightChild, acc);
    return node;
}
```

**Complexity Summary**

| Feature | Algorithm | Time | Space |
|---|---|---|---|
| User Login | Hash Lookup | O(1) avg | O(1) |
| Account Retrieval | BST Search | O(h), average O(log n) under balance assumptions; worst O(n) | O(h) |
| Display All Accounts | In-Order Traversal | O(n) | O(h) |
| Transaction Search | Linear Search | O(n) | O(1) |
| Budget Addition | Linked List Insert | O(1) | O(1) |
| Report Generation | File Scan | O(n) | O(1) |

</details>

---

## 🏗️ System Architecture

Spendexa follows a **Layered Architecture Pattern**:

```
┌──────────────────────────────────────────┐
│           Presentation Layer              │
│      (Console UI, Menus, User Input)      │
├──────────────────────────────────────────┤
│        Application Logic Layer            │
│     (AuthManager, Menu Controllers)        │
├──────────────────────────────────────────┤
│          Business Logic Layer              │
│   (Account, Transaction, Budget, etc.)     │
├──────────────────────────────────────────┤
│           Data Access Layer                │
│     (File I/O, CSV Parsers, Load/Save)     │
├──────────────────────────────────────────┤
│          Data Storage Layer                │
│      (CSV Files: users, transactions...)   │
└──────────────────────────────────────────┘
```

**Module Interaction Flow**

```
User → AuthManager → AccountBST → Account → [Transactions | Investments | Loans]
                                       ↓
                  [BudgetList] ←→ [Goals] ←→ [ReportGenerator] → CSV Export
```

---

## 🧩 OOP Design

**19 Classes**, organized by responsibility:

- **Core Entities:** `User`, `Account`, `Transaction`, `Investment`, `Loan`, `Goal`, `Budget`
- **Manager / Container Classes:** `AuthManager`, `AccountBST`, `BudgetList`
- **Supporting Classes:** `date1`, `ReportGenerator`, `utils`

**Design Principle: Composition over Inheritance**
- `Account` *has-a* `Transaction[]` (array of 100)
- `Account` *has-a* `Investment[]` (array of 50)
- `AuthManager` *has-a* hash table of `User` objects
- `BudgetList` *has-a* chain of `Budget` nodes

Class members are encapsulated with controlled access via getters/setters — for example, `User` exposes no direct mutation of `failedAttempts` or `locked`, enforcing the account-lockout policy strictly through class methods.

---

## 📦 Core Modules

| Module | Purpose | Key Features |
|---|---|---|
| 🔐 **Authentication** | User security | Hash table storage, password validation, account lockout |
| 💳 **Transaction Tracker** | Income/expense logging | Category classification, budget integration, date tracking |
| 📊 **Budget Manager** | Spending limits | Date-bound periods, 80% alert threshold, dynamic allocation |
| 📈 **Investment Portfolio** | Asset tracking | 4 categories — PSX, Crypto, Real Estate, Metals |
| 🏦 **Loan Manager** | Debt tracking | Amortization, repayment processing, remaining balance |
| 🎯 **Goal Tracker** | Savings targets | Progress percentage, deadline monitoring |
| 📄 **Report Generator** | Data export | Cross-module aggregation, CSV format |

---

## Authentication design and limitations

- ✅ Account lockout after **3 failed password attempts**
- ✅ Password policy: minimum 6 characters, requires both letters & digits
- ✅ Password reset gated behind **DOB verification**
- ✅ No direct public access to financial balances (strict encapsulation)

---

The original CSV schema includes a password field and DOB-based recovery. Do not use real credentials or sensitive records in this academic prototype. Encapsulation and hash-table lookup do not establish production-grade security.

## 🗂️ Data Persistence

Spendexa persists all data via structured CSV files:

| File | Schema |
|---|---|
| `users.csv` | `UserId, Name, Email, Password, Currency, Day, Month, Year` |
| `transactions.csv` | `TxId, UserId, Amount, Type, Category, Date` |
| `investments.csv` | `InvId, UserId, Amount, Type, AssetName, Date, Units, CurrentValue` |
| `loans.csv` | `LoanId, UserId, LoanAmount, Rate, StartDate, EndDate, RemainingAmount` |
| `goals.csv` | `GoalId, UserId, GoalName, TargetAmount, CurrentAmount, Deadline` |
| `budgets.csv` | `BudgetId, AccountId, StartAmt, RemainingAmt, SpentAmt, StartDate, EndDate, IsActive` |

Data integrity is enforced via existence checks, empty-line skipping, per-user filtering on load, and bounds-checking against static array limits.

---

## 🛠️ Tech Stack

- **Language:** C++
- **Paradigm:** Object-Oriented Programming (Encapsulation, Abstraction, Composition)
- **Data Structures:** Binary Search Tree, Hash Table (Chaining), Singly Linked List, Static Arrays, Recursion
- **Persistence:** CSV file I/O (`fstream`, `sstream`)
- **Interface:** Console / Terminal UI

---

## 🚀 Getting Started

```bash
# Clone the repository
git clone https://github.com/abdul-hanandev/Spendexa.git
cd Spendexa

# Compile (adjust filenames to your compiler setup)
g++ -std=c++17 *.cpp -o spendexa

# Run
./spendexa
```

> 💡 On first run, the system will auto-create the required CSV files as you register users and add data.

---

## 🖥️ Project Output

<div align="center">

**System Menu & Account Creation**

</div>

```
=====================================
=            Spendexa              =
=====================================

===== SYSTEM MENU =====
1. Login
2. Create Account
3. Exit
```

<div align="center">

**User Dashboard (illustrative console output)**

</div>

```
===== DASHBOARD =====
User: Hanan | Cash: 1000 | Net Worth: 106000 | Goals: 1

1. Refresh Dashboard      6. Loan Menu
2. Change Password        7. Budget Menu
3. Open Finance Menu      8. Generate Report
4. Goals Menu             9. Logout
5. Investment Menu        10. Exit System
```

> 📸 *Full console screenshots (Login, Finance, Goals, Investments, Loans, Budgets, Report Generator) are available in the project documentation.*

---

## 🔮 Future Enhancements

- [ ] **GUI Migration** — Qt or SFML for a modern desktop interface
- [ ] **Real-time Market APIs** — live stock prices & currency conversion
- [ ] **Mobile App** — on-the-go transaction logging
- [ ] **ML-based Analytics** — personalized spending insights & budgeting advice
- [ ] **Cloud Sync** — migrate from CSV to Firebase / AWS for multi-device access
- [ ] **AES Encryption** — secure `users.csv` credentials at rest

---

## Author

[Abdul Hanan](https://github.com/abdul-hanandev) — Software Engineer and Co-Founder & CEO of [Hantalyze](https://hantalyze.com).

[LinkedIn](https://www.linkedin.com/in/abdul-hanandev/) · [GitHub](https://github.com/abdul-hanandev) · [Hantalyze](https://hantalyze.com)

This repository is the original CMP-210 Data Structures & Algorithms coursework. See the [Spendexa-Web demo (sign-in required)](https://spendexa-web.vercel.app/) for the later web rebuild.
