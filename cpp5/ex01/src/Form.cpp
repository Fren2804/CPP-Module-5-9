# include "Bureaucrat.hpp"
# include "Form.hpp"

/*std::cout << "Constructor of Character" << std::endl;
std::cout << "Constructor of Character with name" << std::endl;
std::cout << "Copy Constructor of Character" << std::endl;
std::cout << "Character assignment operator." << std::endl;
std::cout << "Destructor of Character" << std::endl;*/

Form::Form(): _name(""), _signed(false), _gradeSign(150), _gradeExecute(150)
{
    std::cout << "Constructor of Form" << std::endl;
}

Form::Form(const std::string& name, const int gradeSign, const int gradeExecute): _name(name), _signed(false), _gradeSign(gradeSign), _gradeExecute(gradeExecute) 
{
    std::cout << "Constructor of Form with parameters" << std::endl;
    if (gradeSign > 150 || gradeExecute > 150)
    {
        throw GradeTooLowException();
    }
    if (gradeSign < 1 || gradeExecute < 1)
    {
        throw GradeTooHighException();
    }
}

Form::Form(const Form& copyForm): _name(copyForm._name), _signed(copyForm._signed), _gradeSign(copyForm._gradeSign), _gradeExecute(copyForm._gradeExecute)
{
    std::cout << "Copy Constructor of Form" << std::endl;
}

Form& Form::operator=(const Form& copyForm)
{
    if (this != &copyForm)
    {
        this->_signed = copyForm._signed;
    }
    return (*this);
}

void Form::beSigned(const Bureaucrat& bureaucrat)
{
    this->_signed = true;
    std::cout << bureaucrat.getName() << " signed " << this->getName() << std::endl;
}

const std::string& Form::getName() const
{
    return (_name);
}

int Form::getGradeExecute() const
{
    return (_gradeExecute);
}

int Form::getGradeSign() const
{
    return (_gradeSign);
}

bool Form::getSigned() const
{
    return (_signed);
}

void Form::setSigned(bool newStatus)
{
    _signed = newStatus;
}

Form::~Form()
{
    std::cout << "Destructor of Form" << std::endl;
}

const char* Form::GradeTooHighException::what(void) const throw()
{
    return ("Error Grade Too High");
}

const char* Form::GradeTooLowException::what(void) const throw()
{
    return ("Error Grade Too Low");
}

std::ostream& operator<<(std::ostream& os, const Form& form)
{
    return (os << "Name - " << form.getName() << " Signed - " << form.getSigned() << " Grade sign - " << form.getGradeSign() << " Grade execute - " << form.getGradeExecute());
}