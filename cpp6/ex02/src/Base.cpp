#include "Base.hpp"

/*std::cout << "Default constructor of Character" << std::endl;
std::cout << "Constructor of Character with name" << std::endl;
std::cout << "Copy constructor of Character" << std::endl;
std::cout << "Character assignment operator." << std::endl;
std::cout << "Default destructor of Character" << std::endl;*/

Base::~Base()
{
    std::cout << "Default destructor of Base" << std::endl;
}

A::A()
{
    std::cout << "Default constructor of A" << std::endl;
}

A::~A()
{
    std::cout << "Default destructor of A" << std::endl;
}

B::B()
{
    std::cout << "Default constructor of B" << std::endl;
}

B::~B()
{
    std::cout << "Default destructor of B" << std::endl;
}

C::C()
{
    std::cout << "Default constructor of C" << std::endl;
}

C::~C()
{
    std::cout << "Default destructor of C" << std::endl;
}
