#ifndef JSON_H
#define JSON_H

#include <string>
#include <vector>
#include "expense.h"

bool writeExpenseToJson(const Expense& expense, const char* filename);
std::vector<Expense> parseJsonFile(const std::string& filename);

#endif
