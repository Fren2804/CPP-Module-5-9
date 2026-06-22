#pragma once

#include <iostream>

class ScalarConverter
{
private:
    ScalarConverter();
    ScalarConverter(const ScalarConverter& copyScalarConverter);
    ScalarConverter& operator=(const ScalarConverter& copyScalarConverter);
    ~ScalarConverter();
public:
    static void convert(const std::string& convertStd);
};



