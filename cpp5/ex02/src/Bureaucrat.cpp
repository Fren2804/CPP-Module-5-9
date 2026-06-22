# include "Bureaucrat.hpp"
# include "AForm.hpp"

/*std::cout << "Constructor of Character" << std::endl;
std::cout << "Constructor of Character with name" << std::endl;
std::cout << "Copy Constructor of Character" << std::endl;
std::cout << "Character assignment operator." << std::endl;
std::cout << "Destructor of Character" << std::endl;*/

Bureaucrat::Bureaucrat(): _name(""), _grade(150)
{
    std::cout << "Constructor of Bureaucrat" << std::endl;
}

Bureaucrat::Bureaucrat(const std::string& name, int grade): _name(name)
{
    std::cout << "Constructor of Bureaucrat with name and grade" << std::endl;
    if (grade > 150)
    {
        throw GradeTooLowException();
    }
    else if (grade < 1)
    {
        throw GradeTooHighException();
    }
    _grade = grade;
}

Bureaucrat::Bureaucrat(const Bureaucrat& copyBureaucrat):_name(copyBureaucrat._name), _grade(copyBureaucrat._grade)
{
    std::cout << "Copy Constructor of Bureaucrat" << std::endl;
}

void Bureaucrat::incrementGrade()
{
    if ((_grade - 1) < 1)
    {
        throw GradeTooHighException();
    }
    _grade --;
    std::cout << "Successful increase" << std::endl;
}

void Bureaucrat::decrementGrade()
{
    if ((_grade + 1) > 150)
    {
        throw GradeTooLowException();
    }
    _grade ++;
    std::cout << "Successful decrease" << std::endl;
}

void Bureaucrat::signAForm(AForm& aForm)
{
    std::string reason;

    if (aForm.getSigned())
    {
        reason = " is already signed";
    }
    else if (this->getGrade() > aForm.getGradeSign() )
    {
        throw GradeTooLowException();
    }
    else
    {
        aForm.beSigned(*this);
        return ;
    }
    std::cout << this->getName() << " couldn’t sign " << aForm.getName() << reason << std::endl;
}

void Bureaucrat::executeForm(const AForm& aForm)
{
    aForm.execute(*this);
    std::cout << this->getName() << " executed " << aForm.getName() << std::endl;
}

const std::string& Bureaucrat::getName(void) const
{
    return (_name);
}

int Bureaucrat::getGrade(void) const
{
    return (_grade);
}

void Bureaucrat::setGrade(const int newGrade)
{
    if (newGrade < 1)
    {
        throw GradeTooHighException();
    }
    else if (newGrade > 150)
    {
        throw GradeTooLowException();
    }
    _grade = newGrade;
}

Bureaucrat::~Bureaucrat()
{
    std::cout << "Destructor of Bureaucrat" << std::endl;
}

const char* Bureaucrat::GradeTooHighException::what(void) const throw()
{
    return ("Error Grade Too High");
}

const char* Bureaucrat::GradeTooLowException::what(void) const throw()
{
    return ("Error Grade Too Low");
}

Bureaucrat& Bureaucrat::operator=(const Bureaucrat& copyBureaucrat)
{
    std::cout << "Bureaucrat assignment operator." << std::endl;
    if (this != &copyBureaucrat)
    {
        this->_grade = copyBureaucrat.getGrade();
    }
    return (*this);
}

std::ostream& operator<<(std::ostream& str, const Bureaucrat& bureaucrat)
{
    return (str << bureaucrat.getName() << " is " << bureaucrat.getGrade() << " grade");
}