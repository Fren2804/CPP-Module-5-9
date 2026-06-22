#pragma once

#include "AForm.hpp"

class ShrubberyCreationForm : public AForm
{
private:
    const std::string _target;
public:
    ShrubberyCreationForm();
    ShrubberyCreationForm(const std::string& target);
    ShrubberyCreationForm(const ShrubberyCreationForm& copyShrubberyCreationForm);
    ShrubberyCreationForm& operator=(const ShrubberyCreationForm& copyShrubberyCreationForm);
    void execute(const Bureaucrat& executor) const;
    const std::string& getTarget() const;
    ~ShrubberyCreationForm();
    class OutfileErrorException : public std::exception
    {
        const char* what() const throw();
    };
};

