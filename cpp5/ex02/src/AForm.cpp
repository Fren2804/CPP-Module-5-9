# include "Bureaucrat.hpp"
# include "AForm.hpp"

/*std::cout << "Constructor of Character" << std::endl;
std::cout << "Constructor of Character with name" << std::endl;
std::cout << "Copy Constructor of Character" << std::endl;
std::cout << "Character assignment operator." << std::endl;
std::cout << "Destructor of Character" << std::endl;*/

AForm::AForm(): _name(""), _signed(false), _gradeSign(150), _gradeExecute(150)
{
    std::cout << "Constructor of AForm" << std::endl;
}

AForm::AForm(const std::string& name, const int gradeSign, const int gradeExecute): _name(name), _signed(false), _gradeSign(gradeSign), _gradeExecute(gradeExecute) 
{
    std::cout << "Constructor of AForm with parameters" << std::endl;
    if (gradeSign > 150 || gradeExecute > 150)
    {
        throw GradeTooLowException();
    }
    if (gradeSign < 1 || gradeExecute < 1)
    {
        throw GradeTooHighException();
    }
}

AForm::AForm(const AForm& copyAForm): _name(copyAForm._name), _signed(copyAForm._signed), _gradeSign(copyAForm._gradeSign), _gradeExecute(copyAForm._gradeExecute)
{
    std::cout << "Copy Constructor of AForm" << std::endl;
}

AForm& AForm::operator=(const AForm& copyAForm)
{
    if (this != &copyAForm)
    {
        this->_signed = copyAForm._signed;
    }
    return (*this);
}

void AForm::beSigned(const Bureaucrat& bureaucrat)
{
    this->_signed = true;
    std::cout << bureaucrat.getName() << " signed " << this->getName() << std::endl;
}

const std::string& AForm::getName() const
{
    return (_name);
}

int AForm::getGradeExecute() const
{
    return (_gradeExecute);
}

int AForm::getGradeSign() const
{
    return (_gradeSign);
}

bool AForm::getSigned() const
{
    return (_signed);
}

AForm::~AForm()
{
    std::cout << "Destructor of AForm" << std::endl;
}

const char* AForm::GradeTooHighException::what(void) const throw()
{
    return ("Error Grade Too High");
}

const char* AForm::GradeTooLowException::what(void) const throw()
{
    return ("Error Grade Too Low");
}

const char* AForm::NotSignedException::what(void) const throw()
{
    return ("Error Form Not Signed");
}

std::ostream& operator<<(std::ostream& os, const AForm& AForm)
{
    return (os << "Name - " << AForm.getName() << " Signed - " << AForm.getSigned() << " Grade sign - " << AForm.getGradeSign() << " Grade execute - " << AForm.getGradeExecute());
}