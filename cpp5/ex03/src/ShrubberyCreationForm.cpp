#include "ShrubberyCreationForm.hpp"
#include "Bureaucrat.hpp"
#include <fstream> 

/*std::cout << "Constructor of Character" << std::endl;
std::cout << "Constructor of Character with name" << std::endl;
std::cout << "Copy Constructor of Character" << std::endl;
std::cout << "Character assignment operator." << std::endl;
std::cout << "Destructor of Character" << std::endl;*/

ShrubberyCreationForm::ShrubberyCreationForm()
{
    std::cout << "Constructor of ShrubberyCreationForm" << std::endl;
}

ShrubberyCreationForm::ShrubberyCreationForm(const std::string& target): AForm("ShrubberyCreationForm", 25, 5), _target(target)
{
    std::cout << "Constructor of ShrubberyCreationForm with target" << std::endl;
}

ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm& copyShrubberyCreationForm): AForm(copyShrubberyCreationForm)
{
    std::cout << "Copy Constructor of ShrubberyCreationForm" << std::endl;
}

ShrubberyCreationForm& ShrubberyCreationForm::operator=(const ShrubberyCreationForm& copyShrubberyCreationForm)
{
    std::cout << "ShrubberyCreationForm assignment operator." << std::endl;
    if (this != &copyShrubberyCreationForm)
    {
        AForm::operator=(copyShrubberyCreationForm);
    }
    return (*this);
}

void ShrubberyCreationForm::execute(const Bureaucrat& executor) const
{
    std::ofstream outfile;

    if (!this->_signed)
    {
        throw NotSignedException();
    }
    else if (executor.getGrade() > this->getGradeExecute() )
    {
        throw GradeTooLowException();
    }
    outfile.open((this->_target + "_shrubbery").c_str());;
    if (!outfile)
    {
        throw OutfileErrorException();
    }
    outfile << "TREE";
    outfile.close();
}

const std::string& ShrubberyCreationForm::getTarget() const
{
    return (_target);
}

ShrubberyCreationForm::~ShrubberyCreationForm()
{
    std::cout << "Destructor of ShrubberyCreationForm" << std::endl;
}

const char* ShrubberyCreationForm::OutfileErrorException::what() const throw()
{
    return ("Error outfile");
}