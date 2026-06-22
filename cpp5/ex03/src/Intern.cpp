#include "Intern.hpp"
#include <string>

/*std::cout << "Constructor of Character" << std::endl;
std::cout << "Constructor of Character with name" << std::endl;
std::cout << "Copy Constructor of Character" << std::endl;
std::cout << "Character assignment operator." << std::endl;
std::cout << "Destructor of Character" << std::endl;*/

Intern::Intern()
{
    std::cout << "Constructor of Intern" << std::endl;
    _formType[0].name = "shrubbery creation";
    _formType[0].create = &createPresidentialPardonForm;

    _formType[1].name = "robotomy request";
    _formType[1].create = &createRobotomyRequestForm;

    _formType[2].name = "presidential pardon";
    _formType[2].create = &createShrubberyCreationForm;
}

Intern::Intern(const Intern& copyIntern)
{
    std::cout << "Copy Constructor of Intern" << std::endl;
    for (int i = 0; i < 3; i ++)
    {
        _formType[i].name = copyIntern._formType[i].name;
        _formType[i].create = copyIntern._formType[i].create;
    }
}

Intern& Intern::operator==(const Intern& copyIntern)
{
    std::cout << "Intern assignment operator." << std::endl;
    if (this != &copyIntern)
    {
        for (int i = 0; i < 3; i ++)
        {
            _formType[i].name = copyIntern._formType[i].name;
            _formType[i].create = copyIntern._formType[i].create;
        }
    }
    return (*this);
}

AForm* Intern::makeForm(const std::string& nameForm, const std::string& target)
{
    for (int i = 0; i < 3; i ++)
    {
        if (_formType[i].name == nameForm)
        {
            return (_formType[i].create(target));
        }
    }
    throw NotFoundExcepion();
}

AForm* Intern::createPresidentialPardonForm(const std::string& target)
{
    return (new PresidentialPardonForm(target));
}

AForm* Intern::createRobotomyRequestForm(const std::string& target)
{
    return (new RobotomyRequestForm(target));
}

AForm* Intern::createShrubberyCreationForm(const std::string& target)
{
    return (new ShrubberyCreationForm(target));
}

Intern::~Intern()
{
    std::cout << "Destructor of Intern" << std::endl;
}

const char* Intern::NotFoundExcepion::what() const throw()
{
    return ("Class not found");
}
