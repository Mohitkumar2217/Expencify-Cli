#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "../include/expense.h"
#include "../include/json.h"

namespace {
std::string escapeJsonString(const std::string& input) {
    std::string escaped;
    escaped.reserve(input.size());
    for (char ch : input) {
        switch (ch) {
            case '\"': escaped += "\\\""; break;
            case '\\': escaped += "\\\\"; break;
            case '\n': escaped += "\\n"; break;
            case '\r': escaped += "\\r"; break;
            case '\t': escaped += "\\t"; break;
            default:   escaped += ch; break;
        }
    }
    return escaped;
}

bool extractJsonString(const std::string& obj, const std::string& key, std::string& out) {
    std::string marker = "\"" + key + "\": \"";
    size_t keyPos = obj.find(marker);
    if (keyPos == std::string::npos) {
        return false;
    }

    size_t pos = keyPos + marker.size();
    std::string result;
    while (pos < obj.size()) {
        char ch = obj[pos];
        if (ch == '\\' && pos + 1 < obj.size()) {
            char next = obj[pos + 1];
            switch (next) {
                case '\"': result += '\"'; break;
                case '\\': result += '\\'; break;
                case 'n':  result += '\n'; break;
                case 'r':  result += '\r'; break;
                case 't':  result += '\t'; break;
                default:   result += next; break;
            }
            pos += 2;
        } else if (ch == '\"') {
            out = result;
            return true;
        } else {
            result += ch;
            ++pos;
        }
    }
    return false;
}

bool extractJsonInt(const std::string& obj, const std::string& key, int& out) {
    std::string marker = "\"" + key + "\": ";
    size_t keyPos = obj.find(marker);
    if (keyPos == std::string::npos) {
        return false;
    }

    size_t startPos = keyPos + marker.size();
    size_t endPos = obj.find_first_of(",}\n\r ", startPos);
    std::string numStr = obj.substr(startPos, endPos - startPos);
    try {
        size_t parsedPos = 0;
        int parsed = std::stoi(numStr, &parsedPos);
        if (parsedPos != numStr.size()) {
            return false;
        }
        out = parsed;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

std::string serializeExpense(const Expense& expense) {
    return "\n    {\n"
           "         \"id\": " + std::to_string(expense.getId()) + ",\n"
           "         \"description\": \"" + escapeJsonString(expense.getDescription()) + "\",\n"
           "         \"date\": \"" + escapeJsonString(expense.getDate()) + "\",\n"
           "         \"amount\": \"" + std::to_string(expense.getAmount()) + "\"\n"
           "    }\n";
}

bool parseExpenseObject(const std::string& expenseObj, Expense& out) {
    int id = 0;
    std::string description;
    std::string date;
    std::string amountStr;

    if (!extractJsonInt(expenseObj, "id", id) ||
        !extractJsonString(expenseObj, "description", description) ||
        !extractJsonString(expenseObj, "date", date) ||
        !extractJsonString(expenseObj, "amount", amountStr)) {
        return false;
    }

    try {
        size_t parsedPos = 0;
        double amount = std::stod(amountStr, &parsedPos);
        if (parsedPos != amountStr.size()) {
            return false;
        }
        out.setId(id);
        out.setDescription(description);
        out.setDate(date);
        out.setAmount(amount);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}
}

bool writeExpenseToJson(const Expense& expense, const char* filename) {
    if (filename == nullptr) {
        std::cerr << "Error: Invalid filename.\n";
        return false;
    }

    std::string jsonContent;
    std::ifstream file(filename);
    if (file.is_open()) {
        jsonContent.assign((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        file.close();
    }

    std::string newExpenseJson = serializeExpense(expense);
    size_t openBracket = jsonContent.find('[');
    size_t endPos = jsonContent.find_last_of(']');

    if (openBracket != std::string::npos && endPos != std::string::npos && endPos > openBracket) {
        size_t lastObjEnd = jsonContent.rfind('}', endPos);
        if (lastObjEnd != std::string::npos && lastObjEnd > openBracket) {
            jsonContent.insert(endPos, "," + newExpenseJson);
        } else {
            jsonContent.insert(endPos, newExpenseJson);
        }
    } else {
        jsonContent = "[" + newExpenseJson + "]";
    }

    std::ofstream fileout(filename, std::ios::trunc);
    if (!fileout.is_open()) {
        std::cerr << "Error: Unable to open '" << filename << "' for writing.\n";
        return false;
    }

    fileout << jsonContent;
    fileout.close();
    if (!fileout) {
        std::cerr << "Error: Failed to write expense data to '" << filename << "'.\n";
        return false;
    }
    return true;
}

std::vector<Expense> parseJsonFile(const std::string& filename) {
    std::vector<Expense> expenses;

    std::ifstream file(filename);
    if (!file.is_open()) {
        return expenses;
    }

    std::string jsonContent((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    file.close();

    size_t openBracket = jsonContent.find('[');
    size_t endPos = jsonContent.find_last_of(']');
    if (openBracket == std::string::npos || endPos == std::string::npos || endPos <= openBracket) {
        return expenses;
    }

    std::string expensesJson = jsonContent.substr(openBracket + 1, endPos - openBracket - 1);
    size_t startPos = 0;
    size_t objEndPos = expensesJson.find('}');

    while (objEndPos != std::string::npos) {
        std::string expenseObj = expensesJson.substr(startPos, objEndPos - startPos + 1);
        Expense expense;
        if (parseExpenseObject(expenseObj, expense)) {
            expenses.push_back(expense);
        }
        startPos = objEndPos + 1;
        objEndPos = expensesJson.find('}', startPos);
    }

    return expenses;
}