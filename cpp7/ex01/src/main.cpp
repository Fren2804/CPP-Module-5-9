#include "iter.hpp"
#include <iostream>


template <typename U>
void print(U const &x)
{
    std::cout << x << " ";
}

void increment1(int &i)
{
    i ++;
}

void upcase_char(char &c)
{   
    if (c >= 'a' && c <= 'z')
    {
        c = static_cast<char>(c - 'a' + 'A');
    }
}

int main()
{
    int a[] = {1,2,3,4,5};
    const int ac[] = {10, 20, 30};
    char s[] = {'h','e','l','l', 'o','\0'};
    const char sc[] = {'P','e','d','r', 'o', '\0'};

    std::cout << "--- Int ---" << std::endl;
    ::iter(a, 5, print<int>);
    std::cout << std::endl;
    ::iter(a, 5, increment1);
    ::iter(a, 5, print<int>);
    std::cout << std::endl;

    std::cout << "--- Const int ---" << std::endl;
    ::iter(ac, 3, print<int>);
    std::cout << std::endl;
    //::iter(ac, 5, increment1); Error compilacion const


    std::cout << "--- Char ---" << std::endl;
    ::iter(s, 4, print<char>);
    std::cout << std::endl;
    ::iter(s, 4, upcase_char);
    ::iter(s, 4, print<char>);
    std::cout << std::endl;

    std::cout << "--- Const char ---" << std::endl;
    ::iter(sc, 5, print<char>);
    std::cout << std::endl;
    //::iter(sc, 5, upcase_char); Error compilacion const

    return 0;
}
