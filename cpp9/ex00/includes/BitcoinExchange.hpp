#pragma once

#include <iostream>
#include <map>
#include <ctime>

class BitcoinExchange
{
private:
    std::map<std::string, double> _dataBase;
    void _openData();
public:
    BitcoinExchange();
    BitcoinExchange(const BitcoinExchange& copyBitcoinExchange);
    BitcoinExchange& operator=(const BitcoinExchange& copyBitcoinExchange);
    void exchangeFile(const std::string& inputFile);
    bool isValidDate(const std::string& date);
    double findValue(const std::string& date);
    ~BitcoinExchange();
};

