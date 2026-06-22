#include "Bureaucrat.hpp"
#include "AForm.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"
#include "Intern.hpp"

int main(void)
{
    //AForm a("Cpp1", 170, 110);   

    //Cant execute Fran, no grade enough, exception Form not signed
    try
    {
        PresidentialPardonForm a("Jose Pedro");
        Bureaucrat b("Fran", 149);
        b.executeForm(a);
        Bureaucrat c("Felipe", 1);
        c.executeForm(a);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }
    //Cant execute Fran, no grade enough, exception Form not signed
    std::cout << std::endl << "----------------------" << std::endl << std::endl;
    AForm *p;
    Intern in;
    try
    {
        Bureaucrat b("Fran", 14);
        p = in.makeForm("shrubbery creation", "Pedro");
        b.executeForm(*p);
        delete p;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        delete p;
    }    
    //
    std::cout << std::endl << "----------------------" << std::endl << std::endl;
    AForm *r;
    AForm *s;
    try
    {
        Bureaucrat b("Fran", 1);
        p = in.makeForm("shrubbery creation", "Pedro");
        r = in.makeForm("robotomy request", "Juan");
        s = in.makeForm("presidential pardon", "I D K");
        b.signAForm(*p);
        b.signAForm(*r);
        b.signAForm(*s);
        b.executeForm(*p);
        b.executeForm(*r);
        b.executeForm(*s);
        delete p;
        delete r;
        delete s;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        delete p;
        delete r;
        delete s;
    }
    std::cout << std::endl << "----------------------" << std::endl << std::endl;
    AForm *t;
    try
    {
        Bureaucrat b("Fran", 1);
        t = in.makeForm("I dont know", "I D K");
        b.signAForm(*t);
        b.executeForm(*t);
        delete t;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }
    return 0;
}
