#include "Base.hpp"
#include <cstdlib>
#include <ctime>

Base* generate()
{
    int n;

    std::srand(std::time(NULL));
    n = std::rand() % 3;
    if (!n)
    {
        return (new A());
    }
    else if (n == 1)
    {
        return (new B());
    }
    else
    {
        return (new C());
    }
    return (NULL);
}

void identify(Base* p)
{
    if (dynamic_cast<A*>(p))
        std::cout << "A" << std::endl;
    else if (dynamic_cast<B*>(p))
        std::cout << "B" << std::endl;
    else if (dynamic_cast<C*>(p))
        std::cout << "C" << std::endl;
}

void identify(Base& p)
{
    try {
        (void)dynamic_cast<A&>(p);
        std::cout << "A" << std::endl;
        return;
    }
    catch (...)
    {

    }
    try {
        (void)dynamic_cast<B&>(p);
        std::cout << "B" << std::endl;
        return;
    }
    catch (...)
    {

    }
    try {
        (void)dynamic_cast<C&>(p);
        std::cout << "C" << std::endl;
        return;
    }
    catch (...)
    {
        std::cout << "No cast possible" << std::endl;
    }
}

int main(void)
{

    Base *b = generate();
    identify(b);
    identify(*b);
    delete b;
    return 0;
}
