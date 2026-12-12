#ifndef CONSOLE_H_INCLUDED_
#define CONSOLE_H_INCLUDED_

#include <string>

class Console {
public:
	static void enableColor();
	static void clearScreen();
	static void pause();
	static void sleep(const int milliseconds);

	static void printHeader(const std::string& title);
	static void printBorder();
	static void printMenuItem(const std::string& text, const char* color);
	static void printNotice(const std::string& message, const char* color);
	static void showMessage(const std::string& message, const char* color);

	static std::string readLine(const std::string& prompt);
	static char readChoice(const std::string& prompt);
	static std::string readPassword(const std::string& prompt);

private:
	static int readKey();
};

#endif
