#include "Span.hpp"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

int main()
{
    std::srand(std::time(NULL));

    try
    {
        std::cout << "==== TEST 1: Basic ====" << std::endl;
        Span sp(5);
        sp.addNumber(6);
        sp.addNumber(3);
        sp.addNumber(17);
        sp.addNumber(9);
        sp.addNumber(11);

        std::cout << "Shortest span: " << sp.shortestSpan() << std::endl;
        std::cout << "Longest span : " << sp.longestSpan() << std::endl;

        std::cout << "\n==== TEST 2: Error add more ====" << std::endl;
        try
        {
            sp.addNumber(42);
        }
        catch (const std::exception& e)
        {
            std::cerr << "Exception: " << e.what() << std::endl;
        }

        std::cout << "\n==== TEST 3: Limit cases ====" << std::endl;
        Span one(1);
        one.addNumber(5);
        try
        {
            std::cout << one.shortestSpan() << std::endl;
        }
        catch (const std::exception& e)
        {
            std::cerr << "Exception: " << e.what() << std::endl;
        }

        std::cout << "\n==== TEST 4: 10.000 random numbers ====" << std::endl;
        Span big(10000);
        std::vector<int> v;
        for (int i = 0; i < 10000; ++i)
            v.push_back(std::rand());
        big.addRange(v.begin(), v.end());
        std::cout << "Shortest span (big): " << big.shortestSpan() << std::endl;
        std::cout << "Longest span  (big): " << big.longestSpan() << std::endl;

        std::cout << "\n==== TEST 5: Consecutive numbers ====" << std::endl;
        Span seq(10);
        for (int i = 0; i < 10; ++i)
            seq.addNumber(i);

        std::cout << "Shortest span: " << seq.shortestSpan() << std::endl;
        std::cout << "Longest span : " << seq.longestSpan() << std::endl;

        std::cout << "\n==== TEST 6: Negative and more ====" << std::endl;
        Span mix(6);
        mix.addNumber(-10);
        mix.addNumber(0);
        mix.addNumber(50);
        mix.addNumber(-20);
        mix.addNumber(25);
        mix.addNumber(-5);

        std::cout << "Shortest span: " << mix.shortestSpan() << std::endl;
        std::cout << "Longest span : " << mix.longestSpan() << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Exception: " << e.what() << std::endl;
    }
    return 0;
}
