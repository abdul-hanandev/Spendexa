#ifndef FINANCE_MENU_H
#define FINANCE_MENU_H

#include "Account.h"
#include "Transaction.h"
#include "user.h"
#include "auth.h"
#include "Budget.h"
#include "BudgetList.h"

void financeMenu(AuthManager& auth, User* u, Account& userAccount,  BudgetList& budgets);

#endif
