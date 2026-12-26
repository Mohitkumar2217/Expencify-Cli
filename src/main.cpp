#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include "../include/cli.h"
#include "../include/utils.h"

namespace {
struct CommandLineArgs {
    std::string command;
    std::unordered_map<std::string, std::string> options;
};

void printUsage() {
    std::cout << "Usage:\n"
              << "  expense-tracker add --description <desc> --amount <amount>\n"
              << "  expense-tracker update --id <id> --amount <amount>\n"
              << "  expense-tracker delete --id <id>\n"
              << "  expense-tracker list\n"
              << "  expense-tracker summary [--month <1-12>]\n";
}

bool isOptionFlag(const std::string& arg) {
    return arg.size() > 2 && arg.rfind("--", 0) == 0;
}

bool parseCommandLineInput(int argc, char* argv[], CommandLineArgs& out) {
    if (argc < 2) {
        std::cerr << "Error: No command specified.\n";
        return false;
    }

    out.command = argv[1];
    for (int i = 2; i < argc; ++i) {
        std::string arg = argv[i];
        if (!isOptionFlag(arg)) {
            std::cerr << "Error: Unexpected argument '" << arg << "'.\n";
            return false;
        }
        if (i + 1 >= argc || isOptionFlag(argv[i + 1])) {
            std::cerr << "Error: Missing value for option " << arg << ".\n";
            return false;
        }
        if (out.options.find(arg) != out.options.end()) {
            std::cerr << "Error: Duplicate option " << arg << ".\n";
            return false;
        }
        out.options[arg] = argv[++i];
    }

    return true;
}

bool hasOnlyAllowedOptions(
    const std::unordered_map<std::string, std::string>& options,
    const std::vector<std::string>& allowed) {
    for (const auto& [key, value] : options) {
        bool found = false;
        for (const auto& option : allowed) {
            if (key == option) {
                found = true;
                break;
            }
        }
        if (!found) {
            std::cerr << "Error: Unknown option '" << key << "'.\n";
            return false;
        }
    }
    return true;
}

bool getRequiredOption(
    const std::unordered_map<std::string, std::string>& options,
    const std::string& key,
    std::string& value) {
    auto it = options.find(key);
    if (it == options.end()) {
        std::cerr << "Error: Missing required option " << key << ".\n";
        return false;
    }
    value = it->second;
    return true;
}

int handleAdd(CLI& expenseManager, const CommandLineArgs& args) {
    if (!hasOnlyAllowedOptions(args.options, {"--description", "--amount"})) {
        return 1;
    }

    std::string description;
    std::string amountStr;
    if (!getRequiredOption(args.options, "--description", description) ||
        !getRequiredOption(args.options, "--amount", amountStr)) {
        std::cerr << "Usage: expense-tracker add --description <desc> --amount <amount>\n";
        return 1;
    }

    double amount = 0.0;
    if (!parseStrictDouble(amountStr, amount) || !isValidAmount(amount)) {
        std::cerr << "Error: Amount must be a positive finite number.\n";
        return 1;
    }

    return expenseManager.addExpense(description, amount) ? 0 : 1;
}

int handleUpdate(CLI& expenseManager, const CommandLineArgs& args) {
    if (!hasOnlyAllowedOptions(args.options, {"--id", "--amount"})) {
        return 1;
    }

    std::string idStr;
    std::string amountStr;
    if (!getRequiredOption(args.options, "--id", idStr) ||
        !getRequiredOption(args.options, "--amount", amountStr)) {
        std::cerr << "Usage: expense-tracker update --id <id> --amount <amount>\n";
        return 1;
    }

    int id = 0;
    double amount = 0.0;
    if (!parseStrictInt(idStr, id) || id <= 0) {
        std::cerr << "Error: Expense ID must be a positive integer.\n";
        return 1;
    }
    if (!parseStrictDouble(amountStr, amount) || !isValidAmount(amount)) {
        std::cerr << "Error: Amount must be a positive finite number.\n";
        return 1;
    }

    return expenseManager.updateExpense(id, amount) ? 0 : 1;
}

int handleDelete(CLI& expenseManager, const CommandLineArgs& args) {
    if (!hasOnlyAllowedOptions(args.options, {"--id"})) {
        return 1;
    }

    std::string idStr;
    if (!getRequiredOption(args.options, "--id", idStr)) {
        std::cerr << "Usage: expense-tracker delete --id <id>\n";
        return 1;
    }

    int id = 0;
    if (!parseStrictInt(idStr, id) || id <= 0) {
        std::cerr << "Error: Expense ID must be a positive integer.\n";
        return 1;
    }

    return expenseManager.deleteExpense(id) ? 0 : 1;
}

int handleList(const CLI& expenseManager, const CommandLineArgs& args) {
    if (!args.options.empty()) {
        std::cerr << "Error: 'list' does not accept options.\n";
        return 1;
    }

    expenseManager.listExpenses();
    return 0;
}

int handleSummary(const CLI& expenseManager, const CommandLineArgs& args) {
    if (args.options.empty()) {
        expenseManager.summaryAll();
        return 0;
    }

    if (!hasOnlyAllowedOptions(args.options, {"--month"})) {
        return 1;
    }

    int month = 0;
    if (!parseStrictInt(args.options.at("--month"), month) || !isValidMonth(month)) {
        std::cerr << "Error: Month must be an integer between 1 and 12.\n";
        return 1;
    }

    return expenseManager.summarySpecificMonth(month) ? 0 : 1;
}

int dispatchCommand(CLI& expenseManager, const CommandLineArgs& args) {
    if (args.command == "add")     return handleAdd(expenseManager, args);
    if (args.command == "update")  return handleUpdate(expenseManager, args);
    if (args.command == "delete")  return handleDelete(expenseManager, args);
    if (args.command == "list")    return handleList(expenseManager, args);
    if (args.command == "summary") return handleSummary(expenseManager, args);

    std::cerr << "Error: Unknown command '" << args.command << "'.\n";
    printUsage();
    return 1;
}
}

int main(int argc, char* argv[]) {
    CommandLineArgs args;
    if (!parseCommandLineInput(argc, argv, args)) {
        printUsage();
        return 1;
    }

    CLI expenseManager;
    return dispatchCommand(expenseManager, args);
}
