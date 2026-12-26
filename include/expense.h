#ifndef EXPENSE_H
#define EXPENSE_H
#include <string> 

 

class Expense {
    public:
    Expense();
    Expense(int id, std::string date, std::string description, double amount);
    int getId() const;
    double getAmount() const;
    std::string getDescription() const;
    std::string getDate() const;
    void setId(int id);
    void setAmount(double amount);
    void setDescription(std::string description);
    void setDate(std::string date); 
    private:
    int id_;
    std::string date_;
    std::string description_;
    double amount_;
};

#endif