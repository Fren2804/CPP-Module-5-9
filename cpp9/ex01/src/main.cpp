#include <RPN.hpp>
#include <iostream>

int main(int argc, char const *argv[])
{
    if (argc != 2)
    {
        std::cout << "Invalid number of arguments." << std::endl;
        return (1);
    }

    try
    {
        RPN r;
        int result;
        result = r.operate(argv[1]);
        std::cout << "Result : " << result << std::endl;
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
