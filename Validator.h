#ifndef VALIDATOR_H_INCLUDED_
#define VALIDATOR_H_INCLUDED_

#include <string>

class Validator {
public:
	static bool isValidUserName(const std::string& userName);
	static bool isValidPassword(const std::string& password);
	static bool isValidText(const std::string& text);
	static bool isValidPhone(const std::string& phone);
	static bool isValidEmail(const std::string& email);
	static std::string trim(const std::string& text);
	static std::string toLowerCase(const std::string& text);
};

#endif
