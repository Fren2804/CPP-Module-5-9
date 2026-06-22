#include <iostream>
#include <fstream>
#include <map>
#include "BitcoinExchange.hpp"

int main(int argc, char const *argv[])
{
    if (argc != 2)
    {
        std::cout << "Invalid number of arguments." << std::endl;
        return (1);
    }

    try
    {
        BitcoinExchange b;
        b.exchangeFile(argv[1]);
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
