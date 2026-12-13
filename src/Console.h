#pragma once

#include <string>

class Console {
public:
	void enableColor() const;
	void clearScreen() const;
	void pause() const;
	void sleep(const int milliseconds) const;

	void printHeader(const std::string& title) const;
	void printBoxTitle(const std::string& title) const;
	void printMenuTitle(const std::string& title) const;
	void printMenuFooter() const;
	void printBorder() const;
	void printMenuItem(const std::string& text, const char* color) const;
	void printNotice(const std::string& message, const char* color) const;
	void showMessage(const std::string& message, const char* color) const;

	std::string readLine(const std::string& prompt) const;
	char readChoice(const std::string& prompt) const;
	std::string readPassword(const std::string& prompt) const;
};
