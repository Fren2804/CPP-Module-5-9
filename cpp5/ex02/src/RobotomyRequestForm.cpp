#include "RobotomyRequestForm.hpp"
#include "Bureaucrat.hpp"
#include <cstdlib>
#include <ctime> 

/*std::cout << "Constructor of Character" << std::endl;
std::cout << "Constructor of Character with name" << std::endl;
std::cout << "Copy Constructor of Character" << std::endl;
std::cout << "Character assignment operator." << std::endl;
std::cout << "Destructor of Character" << std::endl;*/

RobotomyRequestForm::RobotomyRequestForm()
{
    std::cout << "Constructor of RobotomyRequestForm" << std::endl;
}

RobotomyRequestForm::RobotomyRequestForm(const std::string& target): AForm("RobotomyRequestForm", 72, 45), _target(target)
{
    std::cout << "Constructor of RobotomyRequestForm with target" << std::endl;
}

RobotomyRequestForm::RobotomyRequestForm(const RobotomyRequestForm& copyRobotomyRequestForm): AForm(copyRobotomyRequestForm)
{
    std::cout << "Copy Constructor of RobotomyRequestForm" << std::endl;
}

RobotomyRequestForm& RobotomyRequestForm::operator=(const RobotomyRequestForm& copyRobotomyRequestForm)
{
    std::cout << "RobotomyRequestForm assignment operator." << std::endl;
    if (this != &copyRobotomyRequestForm)
    {
        AForm::operator=(copyRobotomyRequestForm);
    }
    return (*this);
}

void RobotomyRequestForm::execute(const Bureaucrat& executor) const
{
    int num;

    if (!this->_signed)
    {
        throw NotSignedException();
    }
    else if (executor.getGrade() > this->getGradeExecute() )
    {
        throw GradeTooLowException();
    }
    std::srand(std::time(NULL));
    num = std::rand() % 2;
    std::cout << "Some drilling noises " << std::endl;
    if (!num)
    {
        throw RobotFailedException();
    }
    std::cout << this->getTarget() << " has been robotomized " << std::endl;
}

const char* RobotomyRequestForm::RobotFailedException::what() const throw()
{
    return ("Robot failed");
}

const std::string& RobotomyRequestForm::getTarget() const
{
    return (_target);
}

RobotomyRequestForm::~RobotomyRequestForm()
{
    std::cout << "Destructor of RobotomyRequestForm" << std::endl;
}