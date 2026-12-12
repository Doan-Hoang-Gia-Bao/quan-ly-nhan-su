#include "Console.h"

#include <cstdlib>
#include <iostream>
#include "Constants.h"
#include "Validator.h"

#ifdef _WIN32
#define NOMINMAX
#include <conio.h>
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#else
#include <cstdio>
#include <unistd.h>
#endif

using namespace std;

namespace {
const int KEY_BACKSPACE = 8;
const int KEY_DELETE = 127;
const int KEY_FUNCTION = 0;      // phím chức năng, theo sau là một mã nữa
const int KEY_EXTENDED = 224;    // phím mũi tên..., theo sau là một mã nữa
const int KEY_FIRST_VISIBLE = 33;
const int KEY_LAST_VISIBLE = 126;
const int MICROSECONDS_PER_MILLISECOND = 1000;
}

/**********************************************************
* @Description Bật chế độ hiển thị màu ANSI cho console Windows
* @attention Không làm gì trên hệ điều hành khác
**********************************************************/
void Console::enableColor() {
#ifdef _WIN32
	HANDLE hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD dwMode = 0;

	if (hOutput != INVALID_HANDLE_VALUE && GetConsoleMode(hOutput, &dwMode)) {
		SetConsoleMode(hOutput, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
	}
#endif
}

/**********************************************************
* @Description Xóa màn hình và đưa con trỏ về đầu
**********************************************************/
void Console::clearScreen() {
	cout << "\033[2J\033[H";
}

/**********************************************************
* @Description Chờ người dùng nhấn Enter
**********************************************************/
void Console::pause() {
	cout << string(NOTICE_SPACE, ' ') << "Nhan Enter de tiep tuc...";

	string strDummy;
	if (!getline(cin, strDummy)) {
		exit(EXIT_SUCCESS);
	}
}

void Console::sleep(const int milliseconds) {
#ifdef _WIN32
	Sleep(static_cast<DWORD>(milliseconds));
#else
	usleep(static_cast<useconds_t>(milliseconds) * MICROSECONDS_PER_MILLISECOND);
#endif
}

/**********************************************************
* @Description In tiêu đề có viền ở giữa màn hình
**********************************************************/
void Console::printHeader(const string& title) {
	cout << endl;

	cout << COLOR_CYAN
		<< string(BORDER_HEADER_SPACE, ' ')
		<< string(HEADER_BORDER_WIDTH, '=')
		<< endl;

	cout << string(HEADER_SPACE, ' ')
		<< title
		<< endl;

	cout << string(BORDER_HEADER_SPACE, ' ')
		<< string(HEADER_BORDER_WIDTH, '=')
		<< COLOR_RESET
		<< endl;
}

/**********************************************************
* @Description In một dòng viền dấu * trong menu
**********************************************************/
void Console::printBorder() {
	cout << COLOR_CYAN
		<< string(INSIDE_MENU_SPACE, ' ')
		<< string(MENU_BORDER_WIDTH, '*')
		<< COLOR_RESET << endl;
}

/**********************************************************
* @Description In một mục menu có màu
**********************************************************/
void Console::printMenuItem(const string& text, const char* color) {
	cout << color << string(INSIDE_MENU_SPACE, ' ') << text << COLOR_RESET << endl;
}

/**********************************************************
* @Description In thông báo có màu (không chờ người dùng)
**********************************************************/
void Console::printNotice(const string& message, const char* color) {
	cout << endl << string(NOTICE_SPACE, ' ') << color << message << COLOR_RESET << endl;
}

/**********************************************************
* @Description In thông báo có màu rồi chờ người dùng nhấn Enter
**********************************************************/
void Console::showMessage(const string& message, const char* color) {
	Console::printNotice(message, color);
	Console::pause();
}

/**********************************************************
* @Description Nhập một dòng, tự cắt khoảng trắng hai đầu
* @return Chuỗi đã nhập
* @attention Kết thúc chương trình nếu luồng nhập đóng (hết dữ liệu)
**********************************************************/
string Console::readLine(const string& prompt) {
	cout << COLOR_BLUE << string(INSIDE_MENU_SPACE, ' ') << prompt << COLOR_RESET;

	string strLine;
	if (!getline(cin, strLine)) {
		cout << endl;
		exit(EXIT_SUCCESS);
	}

	return Validator::trim(strLine);
}

/**********************************************************
* @Description Nhập lựa chọn menu
* @return Ký tự lựa chọn, '\0' nếu người dùng nhập khác đúng một ký tự
**********************************************************/
char Console::readChoice(const string& prompt) {
	string strInput = Console::readLine(prompt);

	if (strInput.length() != 1) {
		return '\0';
	}

	return strInput[0];
}

/**********************************************************
* @Description Nhập mật khẩu, hiển thị dấu * thay cho ký tự
* @return Chuỗi mật khẩu đã nhập
* @attention Kết thúc khi nhấn Enter, hỗ trợ Backspace
* @attention Bỏ qua khoảng trắng, phím mũi tên và ký tự điều khiển
**********************************************************/
string Console::readPassword(const string& prompt) {
	cout << COLOR_BLUE << string(INSIDE_MENU_SPACE, ' ') << prompt << COLOR_RESET;

	string strPassword;
	while (true) {
		int iKey = Console::readKey();

		if (iKey == '\r' || iKey == '\n' || iKey == EOF) {
			break;
		}

		if (iKey == KEY_FUNCTION || iKey == KEY_EXTENDED) {
			Console::readKey();   // bỏ mã thứ hai của phím đặc biệt
			continue;
		}

		if (iKey == KEY_BACKSPACE || iKey == KEY_DELETE) {
			if (!strPassword.empty()) {
				strPassword.pop_back();
				cout << "\b \b";
			}
			continue;
		}

		if (iKey >= KEY_FIRST_VISIBLE && iKey <= KEY_LAST_VISIBLE) {
			strPassword += static_cast<char>(iKey);
			cout << '*';
		}
	}

	cout << endl;
	return strPassword;
}

/**********************************************************
* @Description Đọc một phím không hiển thị lên màn hình
* @return Mã phím
**********************************************************/
int Console::readKey() {
#ifdef _WIN32
	return _getch();
#else
	return getchar();
#endif
}
