#pragma once

#include <iostream>

class Bureaucrat;

class AForm
{
protected:
    const std::string _name;
    bool _signed;
    const int _gradeSign;
    const int _gradeExecute;
public:
    AForm();
    virtual ~AForm();
    AForm(const std::string& name, const int gradeSign, const int gradeExecute);
    AForm(const AForm& copyAForm);
    AForm& operator=(const AForm& copyAForm);

    void beSigned(const Bureaucrat& bureaucrat);
    virtual void execute(const Bureaucrat& executor) const = 0;

    const std::string& getName(void) const;
    bool getSigned(void) const;
    int getGradeSign(void) const;
    int getGradeExecute(void) const;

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

    class NotSignedException: public std::exception
    {
        public:
            const char* what(void) const throw();
    };
};

std::ostream& operator<<(std::ostream& os, const AForm& AForm);