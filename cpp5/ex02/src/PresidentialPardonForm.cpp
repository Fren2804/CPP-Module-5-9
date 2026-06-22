#include "PresidentialPardonForm.hpp"
#include "Bureaucrat.hpp"

/*std::cout << "Default constructor of Character" << std::endl;
std::cout << "Constructor of Character with name" << std::endl;
std::cout << "Copy constructor of Character" << std::endl;
std::cout << "Character assignment operator." << std::endl;
std::cout << "Default Destructor of Character" << std::endl;*/

PresidentialPardonForm::PresidentialPardonForm()
{
    std::cout << "Constructor of PresidentialPardonForm" << std::endl;
}

PresidentialPardonForm::PresidentialPardonForm(const std::string& target): AForm("PresidentialPardonForm", 25, 5), _target(target)
{
    std::cout << "Constructor of PresidentialPardonForm with target" << std::endl;
}

PresidentialPardonForm::PresidentialPardonForm(const PresidentialPardonForm& copyPresidentialPardonForm): AForm(copyPresidentialPardonForm)
{
    std::cout << "Copy constructor of PresidentialPardonForm" << std::endl;
}

PresidentialPardonForm& PresidentialPardonForm::operator=(const PresidentialPardonForm& copyPresidentialPardonForm)
{
    std::cout << "PresidentialPardonForm assignment operator." << std::endl;
    if (this != &copyPresidentialPardonForm)
    {
        AForm::operator=(copyPresidentialPardonForm);
    }
    return (*this);
}

void PresidentialPardonForm::execute(const Bureaucrat& executor) const
{
    if (!this->_signed)
    {
        throw NotSignedException();
    }
    else if (executor.getGrade() > this->getGradeExecute() )
    {
        throw GradeTooLowException();
    }
    std::cout << this->getTarget() << " has been pardoned by Zaphod Beeblebrox" << std::endl;
}

const std::string& PresidentialPardonForm::getTarget() const
{
    return (_target);
}

PresidentialPardonForm::~PresidentialPardonForm()
{
    std::cout << "Destructor of PresidentialPardonForm" << std::endl;
}