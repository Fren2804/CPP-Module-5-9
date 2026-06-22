#pragma once

#include <iostream>

class Bureaucrat;

class Form
{
private:
    const std::string _name;
    bool _signed;
    const int _gradeSign;
    const int _gradeExecute;
public:
    Form();
    ~Form();
    Form(const std::string& name, const int gradeSign, const int gradeExecute);
    Form(const Form& copyForm);
    Form& operator=(const Form& copyForm);

    void beSigned(const Bureaucrat& bureaucrat);

    const std::string& getName(void) const;
    bool getSigned(void) const;
    int getGradeSign(void) const;
    int getGradeExecute(void) const;

    void setSigned(bool newStatus);

    class GradeTooHighException: public std::exception
    {
        public:
            const char* what(void) const throw();
    };

    class GradeTooLowException: public std::exception
    {
        public:
            const char* what(void) const throw();
    };
};

std::ostream& operator<<(std::ostream& os, const Form& form);