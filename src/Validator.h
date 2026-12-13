#pragma once

#include <string>

class Validator {
public:
	bool isValidUserName(const std::string& userName) const;
	bool isValidPassword(const std::string& password) const;
	bool isValidText(const std::string& text) const;
	bool isValidPhone(const std::string& phone) const;
	bool isValidEmail(const std::string& email) const;
	std::string trim(const std::string& text) const;
	std::string toLowerCase(const std::string& text) const;
};
