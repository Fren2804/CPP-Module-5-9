#include "RPN.hpp"

/*std::cout << "Default constructor of Character" << std::endl;
std::cout << "Constructor of Character with name" << std::endl;
std::cout << "Copy constructor of Character" << std::endl;
std::cout << "Character assignment operator." << std::endl;
std::cout << "Default destructor of Character" << std::endl;*/

RPN::RPN()
{
    //std::cout << "Default constructor of RPN" << std::endl;
}

RPN::RPN(const RPN& copyRPN)
{
    std::cout << "Copy constructor of RPN" << std::endl;
    (void) copyRPN;
}

RPN& RPN::operator=(const RPN& copyRPN)
{
    (void) copyRPN;
    return (*this);
}

int RPN::checkOperator(char c)
{
    if (c == '+')
    {
        return (1);
    }
    else if (c == '-')
    {
        return (2);
    }
    else if (c == '*')
    {
        return (3);
    }
    else if (c == '/')
    {
        return (4);
    }
    return (0);
}

bool RPN::_checkArg(const std::string& operation)
{
    for (std::size_t i = 0; i < operation.length(); i ++)
    {
        if (!isdigit(operation[i]) && operation[i] != ' ' && !checkOperator(operation[i]))
        {
            std::cerr << "Error: " << operation[i] << " not valid character" << std::endl;
            return (false);
        }
        else if (i + 1 < operation.length())
        {
            if (operation[i] != ' ' && operation[i + 1] != ' ')
            {
                std::cerr << "Error: consecutive characters not allowed" << std::endl;
                return (false);
            }
            else if (operation[i] == ' ' && operation[i + 1] == ' ')
            {
                std::cerr << "Error: consecutive spaces not allowed" << std::endl;
                return (false);
            }
        }
    }
    if (operation[0] == ' ')
    {
        std::cerr << "Error: cannot start with space" << std::endl;
        return (false);
    }
    else if (operation[operation.length() - 1] == ' ')
    {
        std::cerr << "Error: cannot finish with space" << std::endl;
        return (false);
    }
    return (true);
}

int RPN::operate(const std::string& operation)
{
    int n1;
    int n2;
    int result;
    int operatorUse;

    if (operation.length() <= 0)
    {
        return (0);
    }
    if (!_checkArg(operation))
    {
        throw std::runtime_error("");
    }
    for (std::size_t i = 0; i < operation.length(); i ++)
    {
        operatorUse = checkOperator(operation[i]);
        if (operation[i] == ' ')
        {
            continue;
        }
        else if(isdigit(operation[i]))
        {
            _numbers.push(operation[i] - '0');
        }
        else if (operatorUse)
        {
            if (_numbers.size() < 2)
            {
                throw std::runtime_error("Error: not enough numbers in the stack");
            }
            else
            {
                n2 = _numbers.top();
                _numbers.pop();
                n1 = _numbers.top();
                _numbers.pop();
                if (operatorUse == 1)
                {
                    result = n1 + n2;
                }
                else if (operatorUse == 2)
                {
                    result = n1 - n2;
                }
                else if (operatorUse == 3)
                {
                    result = n1 * n2;
                }
                else
                {
                    if (n2 == 0)
                    {
                        throw std::runtime_error("Error: divided by 0");
                    }
                    result = n1 / n2;
                }
                _numbers.push(result);
            }
        }
    }
    if (_numbers.size() > 1)
    {
        throw std::runtime_error("Error: not enough operators");
    }
    return (_numbers.top());
}

RPN::~RPN()
{
    //std::cout << "Default destructor of RPN" << std::endl;
}

