#include "validation.hpp"

#include <cctype>
#include <regex>

namespace validation {

bool isValidEmail(const std::string& email) {
    static const std::regex pattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
    return std::regex_match(email, pattern);
}

bool parseId(const std::string& text, int& out) {
    if (text.empty() || text.size() > 10) {
        return false;
    }
    for (char c : text) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    const long long value = std::stoll(text);
    if (value < 1 || value > 2147483647LL) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool isValidText(const std::string& text, std::size_t maxLength) {
    const auto first = text.find_first_not_of(' ');
    return first != std::string::npos && text.size() <= maxLength;
}

}  // namespace validation
