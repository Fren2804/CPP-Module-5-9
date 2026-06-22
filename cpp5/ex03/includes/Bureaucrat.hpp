#pragma once

#include <iostream>

class AForm;

class Bureaucrat
{
private:
    const std::string _name;
    int _grade;
public:
    Bureaucrat();
    ~Bureaucrat();
    Bureaucrat(const std::string& name, int grade);
    Bureaucrat(const Bureaucrat& copyBureaucrat);

    Bureaucrat& operator=(const Bureaucrat& copyBureaucrat);

    const std::string& getName() const;
    int getGrade() const;

    void setGrade(const int grade);

    void signAForm(AForm& aForm);
    void executeForm(const AForm& aForm);

    void incrementGrade();
    void decrementGrade();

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

std::ostream& operator<<(std::ostream& str, const Bureaucrat& bureaucrat);