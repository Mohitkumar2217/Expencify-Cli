#ifndef UTILS_H
#define UTILS_H

#include <string>
#include "expense.h"

std::string getCurrentTime();
int getLastId(const std::string& filename);
double getSummary(const std::string& filename, int month = 0);

bool isValidDescription(const std::string& description);
bool isValidAmount(double amount);
bool isValidMonth(int month);
std::string getMonthName(int month);
std::string formatAmount(double amount);

bool parseStrictInt(const std::string& value, int& result);
bool parseStrictDouble(const std::string& value, double& result);

#endif
