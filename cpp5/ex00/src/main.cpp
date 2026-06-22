#include "Bureaucrat.hpp"

int main(void)
{
    Bureaucrat *b = NULL;

    try
    {
        Bureaucrat c("Pedro", 1);
        std::cout << c << std::endl;
        c.decrementGrade();
        std::cout << c << std::endl;
        c.incrementGrade();
        c.incrementGrade();
       
    }
    catch(const Bureaucrat::GradeTooHighException& e)
    {
        std::cerr << e.what() << std::endl;
    }
    try
    {
        Bureaucrat c("Pedro", -2);
        std::cout << c << std::endl;
        c.decrementGrade();
        std::cout << c << std::endl;
        c.incrementGrade();
        c.incrementGrade();
    }
    catch(const Bureaucrat::GradeTooHighException& e)
    {
        std::cerr << e.what() << std::endl;
    }

    try
    {
        b = new Bureaucrat("Fran", 149);
        std::cout << *b << std::endl;
        b->decrementGrade();
        b->decrementGrade();
    }
    catch(const Bureaucrat::GradeTooLowException& e)
    {
        std::cerr << e.what() << std::endl;
        if (b)
        {
            delete b;
        }
    }

    try
    {
        Bureaucrat c("Pedro", 150);
        std::cout << c << std::endl;
        c.decrementGrade();
        std::cout << c << std::endl;
        c.incrementGrade();
        c.incrementGrade();        
    }
    catch(const Bureaucrat::GradeTooLowException& e)
    {
        std::cerr << e.what() << std::endl;
    }
    
    return 0;
}
