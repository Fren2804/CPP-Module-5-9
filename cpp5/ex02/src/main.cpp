#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"

int main(void)
{
    //AForm a("Cpp1", 170, 110);   

    //Cant sign Fran, no grade enough, exception Grade Low
    try
    {
        PresidentialPardonForm a("Jose Pedro");
        Bureaucrat b("Fran", 149);
        b.signAForm(a);
        Bureaucrat c("Felipe", 1);
        c.executeForm(a);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }
    std::cout << std::endl << "-----------1----------" << std::endl << std::endl;

    //Can sign Fran, cant execute Felipe, Grade too Low
    try
    {
        PresidentialPardonForm a("Jose Pedro");
        Bureaucrat b("Fran", 20);
        b.signAForm(a);
        Bureaucrat c("Felipe", 6);
        c.executeForm(a);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }
    std::cout << std::endl << "-----------2----------" << std::endl << std::endl;
    //Can sign Fran can execute Felipe
    try
    {
        PresidentialPardonForm a("Jose Pedro");
        Bureaucrat b("Fran", 20);
        b.signAForm(a);
        Bureaucrat c("Felipe", 1);
        c.executeForm(a);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }
    std::cout << std::endl << "-----------3----------" << std::endl << std::endl;
    //Cant sign Fran
    try
    {
        RobotomyRequestForm a("Jose Pedro");
        Bureaucrat b("Fran", 100);
        b.signAForm(a);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }
    std::cout << std::endl << "-----------4----------" << std::endl << std::endl;
    //Can sign Fran cant execute
    try
    {
        RobotomyRequestForm a("Jose Pedro");
        Bureaucrat b("Fran", 50);
        b.signAForm(a);
        b.executeForm(a);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }
    std::cout << std::endl << "-----------5----------" << std::endl << std::endl;
    //Can sign and execute, repeat action, 50% chance
    try
    {
        RobotomyRequestForm a("Jose Pedro");
        Bureaucrat b("Fran", 30);
        b.signAForm(a);
        b.executeForm(a);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }
    std::cout << std::endl << "-----------6----------" << std::endl << std::endl;
    //Can sign and execute, check file
    try
    {
        ShrubberyCreationForm a("Jose Pedro");
        Bureaucrat b("Fran", 5);
        b.signAForm(a);
        b.executeForm(a);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }
    
    
    return 0;
}
