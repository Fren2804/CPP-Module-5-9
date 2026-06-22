#include "BitcoinExchange.hpp"
#include <fstream>
#include <cstdlib>

BitcoinExchange::BitcoinExchange()
{
    //std::cout << "Default constructor of BitcoinExchange" << std::endl;
    _openData();
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& copyBitcoinExchange)
{
    (void) copyBitcoinExchange;
    std::cout << "Copy constructor of BitcoinExchange" << std::endl;
    _openData();
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& copyBitcoinExchange)
{
    (void) copyBitcoinExchange;
    return (*this);
}

void BitcoinExchange::_openData()
{
    std::ifstream dataFile("data.csv");
    std::string line;
    std::string date;
    std::string value;
    int countDecimal;

    if (!dataFile.is_open())
    {
        throw std::runtime_error("Error: Data.csv. Could not open file.");
    }
    std::getline(dataFile, line);
    if (line.length() != 18)
    {
        std::cout << line << std::endl;
        throw std::runtime_error("Error: Data.csv. The header file is incorrect.");
    }
    if (line != "date,exchange_rate")
    {
        std::cout << line << std::endl;
        throw std::runtime_error("Error: Data.csv. The header file is incorrect.");
    }
    while (std::getline(dataFile, line))
    {
        countDecimal = 0;
        date = line.substr(0, line.find(','));
        value = line.substr(line.find(',') + 1, line.length());
        if (date.length() <= 0 || value.length() <= 0)
        {
            throw std::runtime_error("Error: Data.csv. Neither date nor exchange_rate can be empty.");
        }
        if (date.length() != 10)
        {
            throw std::runtime_error("Error: Data.csv. Any date invalid length (yyyy-mm-dd).");
        }
        if (!isValidDate(date))
        {
            throw std::runtime_error("");
        }
        for (std::string::iterator it = value.begin(); it != value.end(); ++it)
        {
            if (!isdigit(*it) && (*it != '.'))
            {
                if (*it == '-')
                {
                    throw std::runtime_error("Error: Data.csv. Exchange_rate cannot be a negative value.");
                }
                throw std::runtime_error("Error: Data.csv. Exchange_rate have a non digit character.");
            }
            if (*it == '.')
            {
                countDecimal ++;
            }
            if (countDecimal > 1)
            {
                throw std::runtime_error("Error: Data.csv. Exchange_rate have incorrect format.");
            }
        }
        _dataBase[date] = static_cast<double>(std::atof(value.c_str()));
    }
    if (_dataBase.empty())
    {
        throw std::runtime_error("Error: Data.csv. Empty database.");
    }
}

void BitcoinExchange::exchangeFile(const std::string& inputFile)
{
    std::ifstream data(inputFile.c_str());
    std::string line;
    std::string date;
    std::string value;
    double valueDouble;
    int countDecimal;
    bool status;

    if (!data.is_open())
    {
        throw std::runtime_error("Error: could not open file.");
    }
    std::getline(data, line);
    if (line.length() != 12)
    {
        throw std::runtime_error("Error: inputfile. The header file is incorrect.");
    }
    if (line != "date | value")
    {
        throw std::runtime_error("Error: inputfile. The header file is incorrect.");
    }
    while (std::getline(data, line))
    {
        status = 1;
        countDecimal = 0;
        if (line.find('|') == std::string::npos)
        {
            std::cout << "Error: bad input => " << line << std::endl;
            continue;
        }
        date = line.substr(0, line.find('|'));
        value = line.substr(line.find('|') + 1, line.length());
        if (date.length() <= 0 || value.length() <= 0)
        {
           std::cout << "Error: bad input => " << line << std::endl;
           continue;
        }
        else if (date.length() != 11 || value.length() < 2)
        {
            std::cout << "Error: bad input => " << line << std::endl;
            continue;
        }
        if (date[date.length() - 1] == ' ' && value[0] == ' ')
        {
            date = date.substr(0, date.length() - 1);
            value = value.substr(1, value.length());
        }
        else
        {
            std::cout << "Error: bad input => " << line << std::endl;
            continue;
        }
        if (isValidDate(date))
        {
            for (std::string::iterator it = value.begin(); it != value.end(); ++it)
            {
                if (!isdigit(*it) && (*it != '.'))
                {
                    if (*it == '-')
                    {
                       std::cout << "Error: not a positive number." << std::endl;
                       status = 0;
                       break;
                    }
                    std::cout << "Error: bad input =>" << line << std::endl;
                    status = 0;
                    break;
                }
                if (*it == '.')
                {
                    countDecimal ++;
                }
                if (countDecimal > 1)
                {
                    std::cout << "Error: value bad format => " << value << std::endl;
                    status = 0;
                    break;
                }
            }
            if (!status)
            {
                continue;
            }
            valueDouble = static_cast<double>(std::atof(value.c_str()));
            if (valueDouble > 1000)
            {
                std::cout << "Error: too large number." << std::endl;
                continue;
            }
            valueDouble = valueDouble * findValue(date);
            if (valueDouble < 0)
            {
                continue;
            }
            std::cout << date << " => " << value << " = " << valueDouble << std::endl;;
        }
    }
}

bool BitcoinExchange::isValidDate(const std::string& date)
{
    const int daysMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int countSymbol = 0;
    std::string auxString;
    int auxInt;
    bool leapYear;

    for (std::size_t i = 0; i < date.length(); i ++)
    {
        if (!isdigit(date[i]) && (date[i] != '-'))
        {
            std::cout << "Error: bad input => " << date << std::endl;
            return (false);
        }
        if (date[i] == '-')
        {
            countSymbol ++;
        }
    }
    if (countSymbol != 2)
    {
        std::cout << "Error: bad input => " << date << std::endl;
        return (false);
    }
    auxString = date.substr(0, date.find('-'));
    if (auxString.length() != 4)
    {
        std::cout << "Error: incorrect year =>" << auxString << std::endl;
        return (false);
    }
    auxInt = std::atoi(auxString.c_str());
    if (auxInt < 2008 || auxInt > 2025)
    {
        std::cout << "Error: incorrect year => " << auxString << std::endl;
        return (false);
    }
    if (auxInt % 4 == 0)
    {
        leapYear = true;
    }
    else
    {
        leapYear = false;
    }
    auxString = date.substr(date.find('-') + 1, date.length());
    auxString = auxString.substr(0, auxString.find('-'));
    if (auxString.length() != 2)
    {
        std::cout << "Error: incorrect month => " << auxString << std::endl;
        return (false);
    }
    auxInt = atoi(auxString.c_str());
    for (int i = 1; i <= 12; i ++)
    {
        if (auxInt == i)
        {
            break;
        }
        if (i == 12)
        {
            std::cout << "Error: incorrect month => " << auxString << std::endl;
            return (false);
        }
    }
    auxString = date.substr(date.find('-') + 1, date.length());
    auxString = auxString.substr(auxString.find('-') + 1, auxString.length());
    if (auxString.length() != 2 || atoi(auxString.c_str()) <= 0)
    {
        std::cout << "Error: incorrect day => " << auxString << std::endl;
        return (false);
    }
    if (auxInt == 2 && leapYear && (atoi(auxString.c_str()) == 29))
    {
        return (true);
    }
    if (daysMonth[auxInt - 1] < atoi(auxString.c_str()))
    {
        std::cout << "Error: incorrect month-day => " << auxInt << "-" << auxString << std::endl;
        return (false);
    }
    return (true);
}

double BitcoinExchange::findValue(const std::string& date)
{
    std::map<std::string, double>::iterator it = _dataBase.lower_bound(date);

    if (it == _dataBase.end())
    {
        --it;
    }
    else if (it->first != date)
    {
        if (it != _dataBase.begin())
        {
            --it;
        }
        else
        {
            std::cout << "Error: no earlier date found." << std::endl;
            return (-1);
        }
    }
    return (it->second);
}

BitcoinExchange::~BitcoinExchange()
{
    //std::cout << "Default destructor of BitcoinExchange" << std::endl;
}

