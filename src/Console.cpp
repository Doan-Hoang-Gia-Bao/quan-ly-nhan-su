#include "Console.h"

#include <conio.h>
#include <iostream>
#include <windows.h>
#include "Constants.h"
#include "Validator.h"

using namespace std;

const DWORD VIRTUAL_TERMINAL_FLAG = 0x0004;   // bật xử lý mã ANSI của console Windows
const int KEY_BACKSPACE = 8;
const int KEY_FIRST_VISIBLE = 33;
const int KEY_LAST_VISIBLE = 126;

/**********************************************************
* @Description Bật chế độ hiển thị màu ANSI cho console Windows
**********************************************************/
void Console::enableColor() const {
	HANDLE hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD dwMode = 0;

	if (hOutput != INVALID_HANDLE_VALUE && GetConsoleMode(hOutput, &dwMode)) {
		SetConsoleMode(hOutput, dwMode | VIRTUAL_TERMINAL_FLAG);
	}
}

/**********************************************************
* @Description Xóa màn hình và đưa con trỏ về đầu
**********************************************************/
void Console::clearScreen() const {
	cout << "\033[2J\033[H";
}

/**********************************************************
* @Description Chờ người dùng nhấn Enter
**********************************************************/
void Console::pause() const {
	cout << string(NOTICE_SPACE, ' ') << "Nhan Enter de tiep tuc...";

	string strDummy;
	getline(cin, strDummy);
}

void Console::sleep(const int milliseconds) const {
	Sleep(milliseconds);
}

/**********************************************************
* @Description In tiêu đề có viền ở giữa màn hình
**********************************************************/
void Console::printHeader(const string& title) const {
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
* @Description In tiêu đề trong khung dấu * (dùng cho màn hình đăng nhập)
**********************************************************/
void Console::printBoxTitle(const string& title) const {
	const int iInnerWidth = FRAME_WIDTH - 2;
	int iLeftSpace = (iInnerWidth - static_cast<int>(title.length())) / 2;
	int iRightSpace = iInnerWidth - static_cast<int>(title.length()) - iLeftSpace;

	cout << endl << COLOR_CYAN
		<< string(FRAME_SPACE, ' ') << string(FRAME_WIDTH, '*') << endl
		<< string(FRAME_SPACE, ' ') << '*' << string(iLeftSpace, ' ') << title
		<< string(iRightSpace, ' ') << '*' << endl
		<< string(FRAME_SPACE, ' ') << string(FRAME_WIDTH, '*')
		<< COLOR_RESET << endl;
}

/**********************************************************
* @Description In thanh trên của menu: tiêu đề nằm giữa các dấu *
**********************************************************/
void Console::printMenuTitle(const string& title) const {
	string strTitle = " " + title + " ";
	int iLeftStar = (FRAME_WIDTH - static_cast<int>(strTitle.length())) / 2;
	int iRightStar = FRAME_WIDTH - static_cast<int>(strTitle.length()) - iLeftStar;

	cout << endl << COLOR_CYAN
		<< string(FRAME_SPACE, ' ') << string(iLeftStar, '*') << strTitle
		<< string(iRightStar, '*') << COLOR_RESET << endl;
}

/**********************************************************
* @Description In thanh dưới của menu
**********************************************************/
void Console::printMenuFooter() const {
	cout << COLOR_CYAN
		<< string(FRAME_SPACE, ' ') << string(FRAME_WIDTH, '*')
		<< COLOR_RESET << endl;
}

/**********************************************************
* @Description In một dòng viền dấu * trong menu
**********************************************************/
void Console::printBorder() const {
	cout << COLOR_CYAN
		<< string(INSIDE_MENU_SPACE, ' ')
		<< string(MENU_BORDER_WIDTH, '*')
		<< COLOR_RESET << endl;
}

/**********************************************************
* @Description In một mục menu có màu
**********************************************************/
void Console::printMenuItem(const string& text, const char* color) const {
	cout << color << string(INSIDE_MENU_SPACE, ' ') << text << COLOR_RESET << endl;
}

/**********************************************************
* @Description In thông báo có màu (không chờ người dùng)
**********************************************************/
void Console::printNotice(const string& message, const char* color) const {
	cout << endl << string(NOTICE_SPACE, ' ') << color << message << COLOR_RESET << endl;
}

/**********************************************************
* @Description In thông báo có màu rồi chờ người dùng nhấn Enter
**********************************************************/
void Console::showMessage(const string& message, const char* color) const {
	this->printNotice(message, color);
	this->pause();
}

/**********************************************************
* @Description Nhập một dòng, tự cắt khoảng trắng hai đầu
* @return Chuỗi đã nhập
**********************************************************/
string Console::readLine(const string& prompt) const {
	Validator validator;

	cout << COLOR_BLUE << string(INSIDE_MENU_SPACE, ' ') << prompt << COLOR_RESET;

	string strLine;
	getline(cin, strLine);

	return validator.trim(strLine);
}

/**********************************************************
* @Description Nhập lựa chọn menu
* @return Ký tự lựa chọn, '\0' nếu người dùng nhập khác đúng một ký tự
**********************************************************/
char Console::readChoice(const string& prompt) const {
	string strInput = this->readLine(prompt);

	if (strInput.length() != 1) {
		return '\0';
	}

	return strInput[0];
}

/**********************************************************
* @Description Nhập mật khẩu, hiển thị dấu * thay cho ký tự
* @return Chuỗi mật khẩu đã nhập
* @attention Kết thúc khi nhấn Enter, hỗ trợ Backspace
* @attention Bỏ qua khoảng trắng và ký tự điều khiển
**********************************************************/
string Console::readPassword(const string& prompt) const {
	cout << COLOR_BLUE << string(INSIDE_MENU_SPACE, ' ') << prompt << COLOR_RESET;

	string strPassword;
	int iKey = _getch();

	while (iKey != '\r') {
		if (iKey == KEY_BACKSPACE) {
			if (!strPassword.empty()) {
				strPassword.pop_back();
				cout << "\b \b";
			}
		}
		else if (iKey >= KEY_FIRST_VISIBLE && iKey <= KEY_LAST_VISIBLE) {
			strPassword += static_cast<char>(iKey);
			cout << '*';
		}

		iKey = _getch();
	}

	cout << endl;
	return strPassword;
}
