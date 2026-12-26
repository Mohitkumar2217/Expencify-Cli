#include <algorithm>
#include <cctype>
#include <chrono>
#include <cmath>
#include <format>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "../include/expense.h"
#include "../include/json.h"
#include "../include/utils.h"

// Returns the current date as string in the format "YYYY-MM-DD"
std::string getCurrentTime() {
    auto now = std::chrono::system_clock::now();
    return std::format("{:%Y-%m-%d}", std::chrono::zoned_time{std::chrono::current_zone(), now});
}

// Returns the highest ID from the JSON file, or 0 if empty/missing
int getLastId(const std::string& filename) {
    int maxId = 0;
    std::vector<Expense> expenses = parseJsonFile(filename);
    for (const auto& expense : expenses) {
        if (expense.getId() > maxId) {
            maxId = expense.getId();
        }
    }
    return maxId;
}

// Returns the total amount for the given month (1-12), or all months when month == 0
double getSummary(const std::string& filename, int month) {
    std::vector<Expense> expenses = parseJsonFile(filename);
    double totalAmount = 0.0;

    for (const auto& expense : expenses) {
        if (month == 0) {
            totalAmount += expense.getAmount();
            continue;
        }

        const std::string& date = expense.getDate();
        if (date.size() < 7 || date[4] != '-') {
            continue;
        }

        try {
            int currentMonth = 0;
            if (parseStrictInt(date.substr(5, 2), currentMonth) && currentMonth == month) {
                totalAmount += expense.getAmount();
            }
        } catch (const std::exception&) {
            continue;
        }
    }

    return totalAmount;
}

bool isValidDescription(const std::string& description) {
    return std::any_of(description.begin(), description.end(), [](unsigned char ch) {
        return !std::isspace(ch);
    });
}

bool isValidAmount(double amount) {
    return std::isfinite(amount) && amount > 0.0;
}

bool isValidMonth(int month) {
    return month >= 1 && month <= 12;
}

std::string getMonthName(int month) {
    static const std::vector<std::string> months = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };
    if (!isValidMonth(month)) {
        return "";
    }
    return months[month - 1];
}

std::string formatAmount(double amount) {
    std::ostringstream oss;
    if (std::fabs(amount - std::round(amount)) < 1e-9) {
        oss << std::fixed << std::setprecision(0) << amount;
    } else {
        oss << std::fixed << std::setprecision(2) << amount;
    }
    return "$" + oss.str();
}

bool parseStrictInt(const std::string& value, int& result) {
    if (value.empty() || std::isspace(static_cast<unsigned char>(value.front()))) {
        return false;
    }
    try {
        size_t pos = 0;
        int parsed = std::stoi(value, &pos);
        if (pos != value.size()) {
            return false;
        }
        result = parsed;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool parseStrictDouble(const std::string& value, double& result) {
    if (value.empty() || std::isspace(static_cast<unsigned char>(value.front()))) {
        return false;
    }
    try {
        size_t pos = 0;
        double parsed = std::stod(value, &pos);
        if (pos != value.size() || !std::isfinite(parsed)) {
            return false;
        }
        result = parsed;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}