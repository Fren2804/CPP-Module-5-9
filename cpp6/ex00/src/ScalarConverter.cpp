#include "ScalarConverter.hpp"
#include <cctype>
#include <iomanip>
#include <climits>
#include <cerrno>
#include <cstdlib>

/*std::cout << "Default constructor of Character" << std::endl;
std::cout << "Constructor of Character with name" << std::endl;
std::cout << "Copy constructor of Character" << std::endl;
std::cout << "Character assignment operator." << std::endl;
std::cout << "Default destructor of Character" << std::endl;*/

ScalarConverter::ScalarConverter()
{
    std::cout << "Default constructor of ScalarConverter" << std::endl;
}

ScalarConverter::ScalarConverter(const ScalarConverter& copyScalarConverter)
{
    (void) copyScalarConverter;
    std::cout << "Copy constructor of ScalarConverter" << std::endl;
}

ScalarConverter& ScalarConverter::operator=(const ScalarConverter& copyScalarConverter)
{
    (void) copyScalarConverter;
    return (*this);
}

ScalarConverter::~ScalarConverter()
{
    std::cout << "Default destructor of ScalarConverter" << std::endl;
}

void printValues(int status[4], char charConvert, int intConvert, float floatConvert, double doubleConvert)
{
    if (status[0] == 1)
    {
        std::cout << "char: '" << charConvert << "'" << std::endl;
    }
    else if (status[0] == 2)
    {
        std::cout << "char: Impossible" << std::endl;
    }
    else
    {
        std::cout << "char: Not displayable" << std::endl;
    }
    if (status[1] == 1)
    {
        std::cout << "int: " << intConvert << std::endl;
    }
    else if (status[1] == 2)
    {
        std::cout << "int: Impossible" << std::endl;
    }
    if (status[2] == 1)
    {
        std::cout << "float: " << std::fixed << std::setprecision(1) << floatConvert << "f" << std::endl;
    }
    else if(status[2] == 2)
    {
        std::cout << "float: Impossible" << std::endl;
    }
    if (status[3] == 1)
    {
        std::cout << "double: " << std::fixed << std::setprecision(1) << doubleConvert << std::endl;
    }
    else if (status[3] == 2)
    {
        std::cout << "double: Impossible" << std::endl;
    }
}

int searchNoDigits(const std::string& convertStd)
{
    int noDigits = 0;

    for (__SIZE_TYPE__ i = 0; i < convertStd.length(); i ++)
    {
        if (!isdigit(convertStd[i]))
            noDigits++;
    }
    return (noDigits);
}

int analizeNoDigits(const std::string& convertStd, int *docs)
{
    *docs = 0;

    for(__SIZE_TYPE__ i = 0; i < convertStd.length(); i ++)
    {
        if (convertStd[i] == '+' || convertStd[i] == '-')
        {
            if (i != 0)
            {
                return (1);
            }
        }
        else if (convertStd[i] == '.')
        {
            (*docs) ++;
        }
        else if (convertStd[i] == 'f' && (i + 1 == convertStd.length()) && (*docs) > 0)
        {
            continue;
        }
        else if (isdigit(convertStd[i]))
        {
            continue;
        }
        else
        {
            return (1);
        }
    }
    if ((*docs) > 1)
    {
        return (1);
    }
    return (0);
}

int checkPseudoLiteral(const std::string& convertStd)
{
    const std::string pseudoLiterals[] = {"-inff", "+inff", "nanf", "-inf", "+inf", "nan"};
    const std::string *pseudoAux;
    int status[4];

    for(__SIZE_TYPE__ i = 0; i <= pseudoLiterals->length(); i ++)
    {
        if (pseudoLiterals[i] == convertStd)
        {
            status[0] = 2;
            status[1] = 2;
            status[2] = 0;
            status[3] = 0;
            if (i > 2)
            {
                pseudoAux = &pseudoLiterals[i - 3];
                printValues(status, 0, 0, 0, 0);
                std::cout << "float:" << *pseudoAux << std::endl;
                std::cout << "double:" << pseudoLiterals[i] << std::endl;
            }
            else
            {
                pseudoAux = &pseudoLiterals[i + 3];
                printValues(status, 0, 0, 0, 0);
                std::cout << "float:" << pseudoLiterals[i] << std::endl;
                std::cout << "double:" << *pseudoAux << std::endl;
            }
            return (1);
        }
    }
    return (0);
}

void convertCharInput(const std::string& convertStd, int charPos)
{
    char c;
    int i;
    float f;
    double d;
    int status[4];

    if (charPos)
        c = convertStd[1];
    else
        c = convertStd[0];
    i = static_cast<int>(c);
    f = static_cast<float>(c);
    d = static_cast<double>(c);
    if (c > 31 && c < 127)
        status[0] = 1;
    else
        status[0] = 0;
    status[1] = 1;
    status[2] = 1;
    status[3] = 1;
    printValues(status, c, i, f, d);
}

void checkOverflows(const std::string& convertStd, int status[4])
{
    for (int i = 0; i < 4; i ++)
    {
        status[i] = -1;
    }

    double valD;

    errno = 0;
    valD = std::strtod(convertStd.c_str(), NULL);
    if (errno == ERANGE)
    {
        for (int i = 0; i < 4; i ++)
        {
            status[i] = 2;
        }
    }
    (void) valD;

    float valF;

    errno = 0;
    valF = std::strtof(convertStd.c_str(), NULL);
    if (errno == ERANGE)
    {
        for (int i = 0; i < 3; i ++)
        {
            status[i] = 2;
        }
    }
    (void) valF;

    long valI;

    errno = 0;
    valI = std::strtol(convertStd.c_str(), NULL, 10);
    if (errno == ERANGE || valI < INT_MIN || valI > INT_MAX)
    {
        for (int i = 0; i < 2; i ++)
        {
            status[i] = 2;
        }
    }
    if (valI > 127 || valI < 0)
    {
        status[0] = 2;
    }
}

void convertDoubleInput(const std::string& convertStd)
{
    char c;
    int i;
    float f;
    double d;
    int status[4];

    checkOverflows(convertStd, status);
    d = static_cast<double>(std::strtod(convertStd.c_str(), NULL));
    c = static_cast<char>(d);
    i = static_cast<int>(d);
    f = static_cast<float>(d);

    for (int i = 0; i < 4; i ++)
    {
        if (status[i] == 2)
        {
            continue;
        }
        else
        {
            if (i == 0)
            {
                if (status[0] != 2)
                {
                    if (c > 31 && c < 127)
                    {
                        status[i] = 1;
                    }
                    else
                    {
                        status[i] = 0;
                    }
                }
            }
            else
            {
                status[i] = 1;
            }
        }
    }
    printValues(status, c, i, f, d);
}

void convertFloatInput(const std::string& convertStd)
{
    char c;
    int i;
    float f;
    double d;
    int status[4];

    checkOverflows(convertStd, status);
    if (status[2] == 2)
    {
        convertDoubleInput(convertStd);
        return ;
    }
    f = static_cast<float>(std::strtof(convertStd.c_str(), NULL));
    c = static_cast<char>(f);
    i = static_cast<int>(f);
    d = static_cast<double>(f);

    for (int i = 0; i < 4; i ++)
    {
        if (status[i] == 2)
        {
            continue;
        }
        else
        {
            if (i == 0)
            {
                if (status[0] != 2)
                {
                    if (c > 31 && c < 127)
                    {
                        status[i] = 1;
                    }
                    else
                    {
                        status[i] = 0;
                    }
                }
            }
            else
            {
                status[i] = 1;
            }
        }
    }
    printValues(status, c, i, f, d);
}

void convertIntInput(const std::string& convertStd)
{
    char c;
    int i;
    float f;
    double d;
    int status[4];

    std::cout << "Int" << std::endl;
    checkOverflows(convertStd, status);
    if (status[1] == 2)
    {
        convertDoubleInput(convertStd);
        return ;
    }
    i = static_cast<int>(std::atoi(convertStd.c_str()));
    f = static_cast<float>(i);
    c = static_cast<char>(i);
    d = static_cast<double>(i);


    for (int i = 0; i < 4; i ++)
    {
        if (status[i] == 2)
        {
            continue;
        }
        else
        {
            if (i == 0)
            {
                if (status[0] != 2)
                {
                    if (c > 31 && c < 127)
                    {
                        status[i] = 1;
                    }
                    else
                    {
                        status[i] = 0;
                    }
                }
            }
            else
            {
                status[i] = 1;
            }
        }
    }
    printValues(status, c, i, f, d);
}

void ScalarConverter::convert(const std::string& convertStd)
{
    int noDigits;
    int docs = 0;

    std::cout << "-Testeo borrar: |" << convertStd << "| -" << std::endl;

    if (convertStd.length() <= 0)
    {
        std::cout << "Error: Invalid input" << std::endl;
        return ;
    }
    if (checkPseudoLiteral(convertStd))
        return ;
    noDigits = searchNoDigits(convertStd);
    if (convertStd.length() == 1 && !isdigit(convertStd[0]))
    {
        convertCharInput(convertStd, 0);
    }
    else if (convertStd.length() == 3 && convertStd[0] == '\'' && convertStd[2] == '\'')
    {
        convertCharInput(convertStd, 1);
    }
    else if (noDigits > 3)
    {
        std::cout << "Error: Invalid input" << std::endl;
    }
    else if (analizeNoDigits(convertStd, &docs))
    {
        std::cout << "Error: Invalid input" << std::endl;
    }
    else if (convertStd[convertStd.length() - 1] == 'f')
    {
        convertFloatInput(convertStd);
    }
    else if (docs > 0)
    {
        convertDoubleInput(convertStd);
    }
    else
    {
        convertIntInput(convertStd);
    }
}