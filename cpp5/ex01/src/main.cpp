#include "Bureaucrat.hpp"
#include "Form.hpp"

int main(void)
{
    try
    {
        Form a("Cpp1", 170, 110);
    }
    catch(const Form::GradeTooLowException& e)
    {
        std::cerr << e.what() << std::endl;
    }
    try
    {
        Form a("Cpp1", -3, 110);
    }
    catch(const Form::GradeTooHighException& e)
    {
        std::cerr << e.what() << std::endl;
    }
    try
    {
        Form a("Cpp1", 10, 110);
        Bureaucrat b("Fran", 9);
        std::cout << a << std::endl;
        b.signForm(a);
        std::cout << a << std::endl;
        b.signForm(a);
        Form c("Cpp2", 1, 110);
        std::cout << c << std::endl;
        b.signForm(c);
    }
    catch(const Bureaucrat::GradeTooLowException& e)
    {
        std::cerr << e.what() << std::endl;
    }
    
    
    return 0;
}
