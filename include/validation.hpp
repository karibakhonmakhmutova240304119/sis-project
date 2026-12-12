#ifndef VALIDATION_HPP
#define VALIDATION_HPP

#include <string>

namespace validation {

// Returns true for addresses like name@domain.tld
bool isValidEmail(const std::string& email);

// Parses a positive integer ID (digits only, 1..2147483647). Returns false on bad input.
bool parseId(const std::string& text, int& out);

// Non-empty (after trimming spaces) and not longer than maxLength characters.
bool isValidText(const std::string& text, std::size_t maxLength);

}  // namespace validation

#endif
