#include <PmergeMe.hpp>
#include <iostream>
#include <iomanip>

int comparisonsVector = 0;
int comparisonsDeque = 0;

int main(int argc, char const **argv)
{
    clock_t startVector;
    clock_t endVector;
    clock_t startDeque;
    clock_t endDeque;
    double elapsed;
    std::vector<int> numbersVector;
    std::deque<int> numbersDeque;

    if (argc <= 2)
    {
        std::cout << "At least two numbers" << std::endl;
        return (1);
    }
    try
    {
        PmergeMe p;
        p.checkArgs(argv);
        startVector = clock();
        p.sortVector(numbersVector, argv);
        endVector = clock();
        startDeque = clock();
        p.sortDeque(numbersDeque, argv);
        endDeque = clock();
        elapsed = double(endVector - startVector) / CLOCKS_PER_SEC;
        std::cout << std::fixed << std::setprecision(6);
        std::cout << "Time to process a range of " << argc - 1 << " elements with std::[..] : " << elapsed << " us" << std::endl;
        elapsed = double(endDeque - startDeque) / CLOCKS_PER_SEC;
        std::cout << "Time to process a range of " << argc - 1 << " elements with std::[..] : " << elapsed << " us" << std::endl;

        std::cout << "comparisonsVector: " << comparisonsVector << std::endl;

        std::cout << "comparisonsDeque: " << comparisonsDeque << std::endl;
    }
    catch(const std::exception& e)
    {
        if (std::string(e.what()) != "")
        {
            std::cerr << e.what() << std::endl;
        }
    }
    return 0;
}
