#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include "../include/cli.h"
#include "../include/expense.h"
#include "../include/json.h"
#include "../include/utils.h"

CLI::CLI(std::string storageFile) : storageFile_(std::move(storageFile)) {}

bool CLI::saveExpenses(const std::vector<Expense>& expenses) const {
    const std::string tempFile = storageFile_ + ".tmp";
    std::remove(tempFile.c_str());

    if (expenses.empty()) {
        std::ofstream fileout(tempFile, std::ios::trunc);
        if (!fileout.is_open()) {
            std::cerr << "Error: Unable to open temporary file '" << tempFile << "' for writing.\n";
            return false;
        }
        fileout << "[]";
        fileout.close();
        if (!fileout) {
            std::cerr << "Error: Failed to write to temporary file '" << tempFile << "'.\n";
            std::remove(tempFile.c_str());
            return false;
        }
    } else {
        for (const auto& expense : expenses) {
            if (!writeExpenseToJson(expense, tempFile.c_str())) {
                std::remove(tempFile.c_str());
                return false;
            }
        }
    }

    std::remove(storageFile_.c_str());
    if (std::rename(tempFile.c_str(), storageFile_.c_str()) != 0) {
        std::cerr << "Error: Failed to update '" << storageFile_ << "'.\n";
        std::remove(tempFile.c_str());
        return false;
    }

    return true;
}

bool CLI::addExpense(const std::string& description, double amount) {
    if (!isValidDescription(description)) {
        std::cerr << "Error: Description cannot be empty.\n";
        return false;
    }
    if (!isValidAmount(amount)) {
        std::cerr << "Error: Amount must be a positive finite number.\n";
        return false;
    }

    Expense newExpense;
    newExpense.setId(getLastId(storageFile_) + 1);
    newExpense.setDescription(description);
    newExpense.setDate(getCurrentTime());
    newExpense.setAmount(amount);

    if (!writeExpenseToJson(newExpense, storageFile_.c_str())) {
        return false;
    }

    std::cout << "Expense added successfully (ID: " << newExpense.getId() << ")\n";
    return true;
}

bool CLI::updateExpense(int id, double amount) {
    if (id <= 0) {
        std::cerr << "Error: Expense ID must be a positive integer.\n";
        return false;
    }
    if (!isValidAmount(amount)) {
        std::cerr << "Error: Amount must be a positive finite number.\n";
        return false;
    }

    std::vector<Expense> expenses = parseJsonFile(storageFile_);
    bool found = false;

    for (auto& expense : expenses) {
        if (expense.getId() == id) {
            expense.setAmount(amount);
            expense.setDate(getCurrentTime());
            found = true;
            break;
        }
    }

    if (!found) {
        std::cerr << "Error: Expense with ID " << id << " not found.\n";
        return false;
    }

    if (!saveExpenses(expenses)) {
        return false;
    }

    std::cout << "Expense updated successfully\n";
    return true;
}

bool CLI::deleteExpense(int id) {
    if (id <= 0) {
        std::cerr << "Error: Expense ID must be a positive integer.\n";
        return false;
    }

    std::vector<Expense> updatedExpenses;
    std::vector<Expense> expenses = parseJsonFile(storageFile_);
    bool found = false;

    for (const auto& expense : expenses) {
        if (expense.getId() == id) {
            found = true;
        } else {
            updatedExpenses.push_back(expense);
        }
    }

    if (!found) {
        std::cerr << "Error: Expense with ID " << id << " not found.\n";
        return false;
    }

    if (!saveExpenses(updatedExpenses)) {
        return false;
    }

    std::cout << "Expense deleted successfully\n";
    return true;
}

void CLI::listExpenses() const {
    std::vector<Expense> expenses = parseJsonFile(storageFile_);
    if (expenses.empty()) {
        std::cout << "No expenses found.\n";
        return;
    }

    size_t idWidth = 4;
    size_t dateWidth = 12;
    size_t descWidth = std::string("Description").size() + 2;
    for (const auto& expense : expenses) {
        idWidth = std::max(idWidth, std::to_string(expense.getId()).size() + 2);
        descWidth = std::max(descWidth, expense.getDescription().size() + 2);
    }

    std::cout << std::left
              << std::setw(static_cast<int>(idWidth)) << "ID"
              << std::setw(static_cast<int>(dateWidth)) << "Date"
              << std::setw(static_cast<int>(descWidth)) << "Description"
              << "Amount\n";

    for (const auto& expense : expenses) {
        std::cout << std::left
                  << std::setw(static_cast<int>(idWidth)) << expense.getId()
                  << std::setw(static_cast<int>(dateWidth)) << expense.getDate()
                  << std::setw(static_cast<int>(descWidth)) << expense.getDescription()
                  << formatAmount(expense.getAmount()) << "\n";
    }
}

void CLI::summaryAll() const {
    std::cout << "Total expenses: " << formatAmount(getSummary(storageFile_, 0)) << "\n";
}

bool CLI::summarySpecificMonth(int month) const {
    if (!isValidMonth(month)) {
        std::cerr << "Error: Month must be an integer between 1 and 12.\n";
        return false;
    }

    std::cout << "Total expenses for " << getMonthName(month)
              << ": " << formatAmount(getSummary(storageFile_, month)) << "\n";
    return true;
}
