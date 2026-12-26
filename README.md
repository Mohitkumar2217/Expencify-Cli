# Expense Tracker CLI

A lightweight C++20 command-line application for tracking personal expenses stored locally in a JSON file (`expenses.json`).

<<<<<<< HEAD
Inspired by the [Expense Tracker project on roadmap.sh](https://roadmap.sh/projects/expense-tracker).
=======

## Features

- **Add** expenses with a description and positive amount (auto-incremented ID and current date)
- **Update** an existing expense's amount by ID
- **Delete** an expense by ID
- **List** all expenses in a formatted table
- **Summary** of total expenses overall or for a specific month (`1`–`12`)
- **Input validation & error handling** for invalid amounts (negative, zero, non-finite), empty descriptions, invalid/non-existent IDs, duplicate/unknown options, missing option values, and invalid months
- **Zero external dependencies** — uses only the C++ standard library

## Project Structure

```text
Expencify-Cli/
├── include/
│   ├── cli.h        # CLI class declaration
│   ├── expense.h    # Expense data model
│   ├── json.h       # JSON read/write helpers
│   └── utils.h      # Validation, formatting, and date/summary helpers
├── src/
│   ├── cli.cpp      # Expense management commands
│   ├── expense.cpp  # Expense model implementation
│   ├── json.cpp     # JSON serialization and parsing
│   ├── main.cpp     # Entry point and modular CLI argument dispatcher
│   └── utils.cpp    # Utility functions
├── MakeFile
└── README.md
```

## Requirements

- A C++20-compatible compiler (`g++` 13+ or equivalent)
- Optional: `make`

## Build

Using `g++` directly:

```powershell
g++ -std=c++20 -Wall -Werror -Wextra src/cli.cpp src/expense.cpp src/json.cpp src/main.cpp src/utils.cpp -o expense-tracker.exe
```

Or using `make`:

```powershell
make -f MakeFile
```

To remove build artifacts:

```powershell
make -f MakeFile clean
```

## Usage

> **PowerShell note:** Prefix local executables with `.\` (for example, `.\expense-tracker.exe`). To run `expense-tracker` without `.\` from any directory, add the project folder to your Windows `PATH` and restart your terminal.

```powershell
# Add expenses
.\expense-tracker.exe add --description "Lunch" --amount 20
# Expense added successfully (ID: 1)

.\expense-tracker.exe add --description "Dinner" --amount 10
# Expense added successfully (ID: 2)

# List all expenses
.\expense-tracker.exe list
# ID  Date        Description  Amount
# 1   2026-12-26  Lunch        $20
# 2   2026-12-26  Dinner       $10

# Update an expense amount
.\expense-tracker.exe update --id 1 --amount 25
# Expense updated successfully

# Show total expenses
.\expense-tracker.exe summary
# Total expenses: $35

# Delete an expense
.\expense-tracker.exe delete --id 2
# Expense deleted successfully

# Show total expenses again
.\expense-tracker.exe summary
# Total expenses: $25

# Show total expenses for a specific month (1-12)
.\expense-tracker.exe summary --month 12
# Total expenses for December: $25
```

### Commands Reference

| Command | Options | Description |
| --- | --- | --- |
| `add` | `--description <desc> --amount <amount>` | Add a new expense |
| `update` | `--id <id> --amount <amount>` | Update an existing expense's amount |
| `delete` | `--id <id>` | Delete an expense by ID |
| `list` | *(none)* | Display all recorded expenses |
| `summary` | `[--month <1-12>]` | Show total expenses, optionally filtered by month |

## Data Storage

Expenses are saved automatically to `expenses.json` in the current working directory:

```json
[
    {
         "id": 1,
         "description": "Lunch",
         "date": "2026-12-26",
         "amount": "20.000000"
    }
]
```

## Error Handling

The CLI exits with status code `1` and prints an error message to `stderr` for invalid inputs, including:

- Missing, unknown, or duplicate options / missing option values
- Empty or whitespace-only descriptions
- Negative, zero, non-numeric, or non-finite (`nan`/`inf`) amounts
- Non-integer, non-positive, or non-existent expense IDs
- Month values outside `1`–`12`
- File read/write failures
