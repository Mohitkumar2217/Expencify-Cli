#ifndef CLI_H
#define CLI_H

#include <string>
#include <vector>
#include "expense.h"

class CLI
{
public:
    explicit CLI(std::string storageFile = "expenses.json");

    bool addExpense(const std::string& description, double amount);
    bool updateExpense(int id, double amount);
    bool deleteExpense(int id);
    void listExpenses() const;
    void summaryAll() const;
    bool summarySpecificMonth(int month) const;

private:
    bool saveExpenses(const std::vector<Expense>& expenses) const;
    std::string storageFile_;
};

#endif
