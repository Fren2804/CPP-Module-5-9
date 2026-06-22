#pragma once

#include <set>
#include <iostream>

class Span
{
private:
    std::multiset<int> _numbers;
    unsigned int _maxSize;
public:
    Span();
    Span(unsigned int maxSize);
    Span(const Span &copySpan);
    Span& operator=(const Span &copySpan);
    void addNumber(int number);
    unsigned int shortestSpan();
    unsigned int longestSpan();
    ~Span();

    template <typename Iter>
    void addRange(Iter begin, Iter end)
    {
        unsigned int rangeSize = std::distance(begin, end);
        if (_numbers.size() + rangeSize > _maxSize)
            throw std::runtime_error("Not enough space in Span to add this range");
        _numbers.insert(begin, end);
    }
};