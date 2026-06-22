#pragma once

#include "AForm.hpp"

class PresidentialPardonForm : public AForm
{
private:
    const std::string _target;
public:
    PresidentialPardonForm();
    PresidentialPardonForm(const std::string& target);
    PresidentialPardonForm(const PresidentialPardonForm& copyPresidentialPardonForm);
    PresidentialPardonForm& operator=(const PresidentialPardonForm& copyPresidentialPardonForm);
    void execute(const Bureaucrat& executor) const;
    const std::string& getTarget() const;
    ~PresidentialPardonForm();
};