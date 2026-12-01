#ifndef INPUT_VALIDATOR_H
#define INPUT_VALIDATOR_H

#include <string>

class InputValidator
{
public:
    static int getIntInRange(
        const std::string& prompt,
        int minimum,
        int maximum
    );

    static std::string getRequiredString(
        const std::string& prompt,
        std::size_t maximumLength
    );

private:
    static std::string trim(const std::string& value);
};

#endif
