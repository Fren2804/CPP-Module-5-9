#include <iostream>
#include <vector>
#include <list>
#include "easyfind.hpp"

int main()
{
    std::cout << "=== Test with std::vector ===" << std::endl;
    std::vector<int> v;
    for (int i = 0; i < 5; ++i)
        v.push_back(i * 2);
    try {
        std::vector<int>::iterator it = easyfind(v, 4);
        std::cout << "Value found: " << *it << std::endl;
    } catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    try {
        easyfind(v, 9);  // Not found
    } catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    std::cout << "\n=== Test with std::list ===" << std::endl;
    std::list<int> lst;
    for (int i = 1; i <= 5; ++i)
        lst.push_back(i * 3);

    try {
        std::list<int>::iterator it = easyfind(lst, 6);
        std::cout << "Value found: " << *it << std::endl;
    } catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    try {
        easyfind(lst, 99); //Not found
    } catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }

    return 0;
}
