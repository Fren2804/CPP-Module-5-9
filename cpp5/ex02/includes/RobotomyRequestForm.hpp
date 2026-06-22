#pragma once

#include "AForm.hpp"

class RobotomyRequestForm: public AForm
{
private:
    const std::string _target;
public:
    RobotomyRequestForm();
    RobotomyRequestForm(const std::string& target);
    RobotomyRequestForm(const RobotomyRequestForm& copyRobotomyRequestForm);
    RobotomyRequestForm& operator=(const RobotomyRequestForm& copyRobotomyRequestForm);
    void execute(const Bureaucrat& executor) const;
    const std::string& getTarget() const;
    ~RobotomyRequestForm();
    class RobotFailedException : public std::exception
    {
        const char* what() const throw();
    };
};