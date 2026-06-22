#pragma once

#include <iostream>
#include <stack>

class RPN
{
private:
    std::stack<int> _numbers;
    bool _checkArg(const std::string& operation);
public:
    RPN();
    RPN(const RPN& copyRPN);
    RPN& operator=(const RPN& copyRPN);
    int operate(const std::string& operation);
    int checkOperator(char c);
    ~RPN();
};

