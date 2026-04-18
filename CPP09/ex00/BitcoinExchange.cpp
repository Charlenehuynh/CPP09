#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <stdexcept>
#include <cctype>

namespace {

static std::string trim(const std::string& s)
{
    std::string::size_type start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start])))
        ++start;
    std::string::size_type end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1])))
        --end;
    return s.substr(start, end - start);
}

static bool parseFloatStrict(const std::string& input, float& out)
{
    std::istringstream ss(input);
    ss >> out;
    return !ss.fail() && ss.eof();
}

static bool isLeapYear(int year)
{
    if (year % 400 == 0)
        return true;
    if (year % 100 == 0)
        return false;
    return (year % 4 == 0);
}

}

BitcoinExchange::BitcoinExchange() {}
BitcoinExchange::BitcoinExchange(const BitcoinExchange& other) : db(other.db) {}
BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other)
{
    if (this != &other)
        db = other.db;
    return *this;
}
BitcoinExchange::~BitcoinExchange() {}

void BitcoinExchange::loadDatabase(const std::string& filename)
{
    std::ifstream file(filename.c_str());
    if (!file.is_open())
        throw std::runtime_error("Error: could not open file.");
    
    std::string line;
    if (!std::getline(file, line) || trim(line) != "date,exchange_rate")
        throw std::runtime_error("Error: bad database format.");
    while (std::getline(file, line))
    {
        std::istringstream ss(line);
        std::string date, rateStr;
        if (!std::getline(ss, date, ',') || !std::getline(ss, rateStr))
        {
            std::cerr << "Error: Invalid database format." << std::endl;
            continue;
        }
        date = trim(date);
        rateStr = trim(rateStr);
        float rate = 0.0f;
        if (!isValidDate(date) || !parseFloatStrict(rateStr, rate))
        {
            std::cerr << "Error: Invalid database line => " << line << std::endl;
            continue;
        }
        db[date] = rate;
    }
}

bool BitcoinExchange::isValidDate(const std::string& date) const
{
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
        return false;

    for (std::string::size_type i = 0; i < date.size(); ++i)
    {
        if (i == 4 || i == 7)
            continue;
        if (!std::isdigit(static_cast<unsigned char>(date[i])))
            return false;
    }

    int year = std::atoi(date.substr(0, 4).c_str());
    int month = std::atoi(date.substr(5, 2).c_str());
    int day = std::atoi(date.substr(8, 2).c_str());
    if (month < 1 || month > 12)
        return false;

    static const int daysPerMonth[12] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };
    int maxDay = daysPerMonth[month - 1];
    if (month == 2 && isLeapYear(year))
        maxDay = 29;
    if (day < 1 || day > maxDay)
        return false;

    return true;
}

bool BitcoinExchange::isValidValue(const std::string& val) const
{
    float out = 0.0f;
    return parseFloatStrict(val, out);
}

float BitcoinExchange::getRate(const std::string& date) const
{
    std::map<std::string, float>::const_iterator it = db.lower_bound(date);
   if (it == db.end() || it->first != date)
   {
       if (it == db.begin())
           return 0.0f;
       --it;
   }
   return it->second;
}

void BitcoinExchange::processInput(const std::string& filename) const
{
    std::ifstream file(filename.c_str());
    if (!file.is_open())    
    {
        std::cerr << "Error: could not open file." << std::endl;
        return;
    }
    std::string line;
    std::getline(file, line);
    while (std::getline(file, line))
    {
        std::string::size_type sep = line.find('|');
        if (sep == std::string::npos)        
        {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }
        std::string date = trim(line.substr(0, sep));
        std::string valueStr = trim(line.substr(sep + 1));

        if (!isValidDate(date))
        {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }
        if (!isValidValue(valueStr))
        {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }

        float value = 0.0f;
        parseFloatStrict(valueStr, value);

        if (value < 0)
        {
            std::cerr << "Error: not a positive number." << std::endl;
            continue;
        }
        if (value > 1000)
        {
            std::cerr << "Error: too large a number." << std::endl;
            continue;
        }
        float rate = getRate(date);
        std::cout << date << " => " << value << " = " << value * rate << std::endl;
    }
}  
