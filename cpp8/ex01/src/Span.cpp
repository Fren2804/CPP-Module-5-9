#include "Span.hpp"

/*std::cout << "Default constructor of Character" << std::endl;
std::cout << "Constructor of Character with name" << std::endl;
std::cout << "Copy constructor of Character" << std::endl;
std::cout << "Character assignment operator." << std::endl;
std::cout << "Default destructor of Character" << std::endl;*/

Span::Span()
{
    std::cout << "Default constructor of Span" << std::endl;
}

Span::Span(unsigned int maxSize): _maxSize(maxSize)
{
    std::cout << "Constructor of Span with maxSize" << std::endl;
}

Span::Span(const Span& copySpan): _numbers(copySpan._numbers), _maxSize(copySpan._maxSize) 
{
    std::cout << "Copy constructor of Span" << std::endl;  
}

Span& Span::operator=(const Span& copySpan)
{
    std::multiset<int>::iterator it;

    if (this != &copySpan)
    {
        _maxSize = copySpan._maxSize;
        _numbers = copySpan._numbers;
    }
    return (*this);
}

void Span::addNumber(int number)
{
    if (_numbers.size() >= _maxSize)
    {
        throw std::runtime_error("Span is already full");
    }
    _numbers.insert(number);
}

unsigned int Span::shortestSpan()
{
    std::multiset<int>::iterator it;
    unsigned int shortSpan;
    int previousNumber;

    if (_numbers.size() < 2)
        throw std::runtime_error("Not enough elements to find a span");
    shortSpan = 4294967295;
    it = _numbers.begin();
    while(it != _numbers.end())
    {
        previousNumber = *it;
        ++it;
        if ((unsigned int)(*it - previousNumber) < shortSpan)
        {
            shortSpan = *it - previousNumber;
        }
    }
    return (shortSpan);
}

unsigned int Span::longestSpan()
{
    unsigned int longSpan;
    std::multiset<int>::iterator itEnd = _numbers.end();

    if (_numbers.size() < 2)
        throw std::runtime_error("Not enough elements to find a span");
    --itEnd;  
    longSpan = *itEnd - *_numbers.begin();
    return (longSpan);
}

Span::~Span()
{
    std::cout << "Default destructor of Span" << std::endl;
}

