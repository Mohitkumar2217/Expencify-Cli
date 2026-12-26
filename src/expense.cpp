#include <iostream>
#include <string> 
#include "../include/expense.h"

Expense::Expense() : id_(0), amount_(0.0) {}
Expense::Expense(int id, std::string date, std::string description, double amount) 
    : id_(id),
      date_(date),
      description_(description),
      amount_(amount) {}

int Expense::getId() const {
    return id_;
}
double Expense::getAmount() const {
    return amount_;
}
std::string Expense::getDescription() const {
    return description_;
}
std::string Expense::getDate() const {
    return date_;
}
void Expense::setId(int id) {
    this->id_ = id;
}
void Expense::setAmount(double amount) {
    this->amount_ = amount;
}
void Expense::setDate(std::string date) {
    this->date_ = date;
}
void Expense::setDescription(std::string description) {
    this->description_ = description;
}