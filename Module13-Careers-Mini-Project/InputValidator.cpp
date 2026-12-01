#include "InputValidator.h"

#include <cctype>
#include <iostream>
#include <sstream>

std::string InputValidator::trim(const std::string& value)
{
    std::size_t start = 0;
    while (start < value.size() &&
           std::isspace(static_cast<unsigned char>(value[start])))
    {
        ++start;
    }

    std::size_t end = value.size();
    while (end > start &&
           std::isspace(static_cast<unsigned char>(value[end - 1])))
    {
        --end;
    }

    return value.substr(start, end - start);
}

int InputValidator::getIntInRange(
    const std::string& prompt,
    int minimum,
    int maximum
)
{
    while (true)
    {
        std::cout << prompt;

        std::string line;
        std::getline(std::cin, line);
        line = trim(line);

        std::stringstream parser(line);
        int value;
        char extra;

        if (!(parser >> value) || (parser >> extra))
        {
            std::cout << "Invalid input. Please enter a whole number.\n";
            continue;
        }

        if (value < minimum || value > maximum)
        {
            std::cout << "Invalid range. Enter a value from "
                      << minimum << " to " << maximum << ".\n";
            continue;
        }

        return value;
    }
}

std::string InputValidator::getRequiredString(
    const std::string& prompt,
    std::size_t maximumLength
)
{
    while (true)
    {
        std::cout << prompt;

        std::string value;
        std::getline(std::cin, value);
        value = trim(value);

        if (value.empty())
        {
            std::cout << "Invalid input. This field cannot be empty.\n";
            continue;
        }

        if (value.size() > maximumLength)
        {
            std::cout << "Invalid input. Maximum length is "
                      << maximumLength << " characters.\n";
            continue;
        }

        return value;
    }
}
