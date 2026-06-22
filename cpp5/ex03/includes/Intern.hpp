#pragma once

#include <iostream>
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"

class Intern
{
    public:
        struct FormType 
        {
            std::string name;
            AForm* (*create)(std::string const & target);
        };
    private:
        FormType _formType[3];
        static AForm* createPresidentialPardonForm(const std::string& target);
        static AForm* createRobotomyRequestForm(const std::string& target);
        static AForm* createShrubberyCreationForm(const std::string& target);
    public:
        Intern();
        Intern(const Intern& copyIntern);
        Intern& operator==(const Intern& copyIntern);
        AForm* makeForm(const std::string& nameForm, const std::string& target);
        ~Intern();
        class NotFoundExcepion : public std::exception
        {
            const char* what() const throw();
        };
};