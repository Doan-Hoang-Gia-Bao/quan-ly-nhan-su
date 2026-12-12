#include "Validator.h"

#include <cctype>
#include "Constants.h"

using namespace std;

/**********************************************************
* @Description Kiểm tra username hợp lệ
* @return true nếu hợp lệ
* @attention Chỉ gồm chữ, số, dấu _ và không trùng tên file hệ thống
**********************************************************/
bool Validator::isValidUserName(const string& userName) {
	if (userName.empty() || userName.length() > MAX_USERNAME_LENGTH) {
		return false;
	}

	for (char cChar : userName) {
		if (!isalnum(static_cast<unsigned char>(cChar)) && cChar != '_') {
			return false;
		}
	}

	// Tránh ghi đè Administrators.txt / Employees.txt khi tạo file [username].txt
	// (Windows không phân biệt hoa thường nên so sánh dạng chữ thường)
	string strFileName = Validator::toLowerCase(userName + FILE_EXTENSION);
	if (strFileName == Validator::toLowerCase(ADMIN_FILE) || strFileName == Validator::toLowerCase(EMPLOYEE_FILE)) {
		return false;
	}

	return true;
}

/**********************************************************
* @Description Kiểm tra password hợp lệ
* @return true nếu hợp lệ
* @attention Độ dài MIN_PASSWORD_LENGTH..MAX_PASSWORD_LENGTH, không chứa khoảng trắng
* @attention Không được trùng password mặc định
**********************************************************/
bool Validator::isValidPassword(const string& password) {
	if (password.length() < MIN_PASSWORD_LENGTH || password.length() > MAX_PASSWORD_LENGTH) {
		return false;
	}

	for (char cChar : password) {
		if (!isgraph(static_cast<unsigned char>(cChar))) {
			return false;
		}
	}

	return password != DEFAULT_PASSWORD;
}

/**********************************************************
* @Description Kiểm tra chuỗi văn bản (họ tên, địa chỉ) hợp lệ
* @return true nếu không rỗng, không quá dài, không có ký tự điều khiển
**********************************************************/
bool Validator::isValidText(const string& text) {
	if (text.empty() || text.length() > MAX_TEXT_LENGTH) {
		return false;
	}

	for (char cChar : text) {
		if (iscntrl(static_cast<unsigned char>(cChar))) {
			return false;
		}
	}

	return true;
}

/**********************************************************
* @Description Kiểm tra số điện thoại hợp lệ
* @return true nếu đủ PHONE_LENGTH chữ số
**********************************************************/
bool Validator::isValidPhone(const string& phone) {
	if (phone.length() != PHONE_LENGTH) {
		return false;
	}

	for (char cDigit : phone) {
		if (!isdigit(static_cast<unsigned char>(cDigit))) {
			return false;
		}
	}

	return true;
}

/**********************************************************
* @Description Kiểm tra email hợp lệ dạng ten@tenmien.xx
* @return true nếu hợp lệ
* @attention Đúng một ký tự @, phần tên và phần tên miền không rỗng
* @attention Tên miền có dấu chấm, không có hai dấu chấm liên tiếp
**********************************************************/
bool Validator::isValidEmail(const string& email) {
	const string LOCAL_SYMBOLS = "._%+-";
	const string DOMAIN_SYMBOLS = ".-";

	size_t iAtPos = email.find('@');
	if (email.length() > MAX_EMAIL_LENGTH || iAtPos == string::npos || iAtPos == 0 || iAtPos != email.rfind('@')) {
		return false;
	}

	string strLocal = email.substr(0, iAtPos);
	for (char cChar : strLocal) {
		if (!isalnum(static_cast<unsigned char>(cChar)) && LOCAL_SYMBOLS.find(cChar) == string::npos) {
			return false;
		}
	}

	string strDomain = email.substr(iAtPos + 1);
	size_t iLastDot = strDomain.rfind('.');
	if (iLastDot == string::npos || strDomain.front() == '.' || strDomain.back() == '.' || strDomain.find("..") != string::npos) {
		return false;
	}

	if (strDomain.length() - iLastDot - 1 < MIN_TOP_LEVEL_DOMAIN_LENGTH) {
		return false;
	}

	for (char cChar : strDomain) {
		if (!isalnum(static_cast<unsigned char>(cChar)) && DOMAIN_SYMBOLS.find(cChar) == string::npos) {
			return false;
		}
	}

	return true;
}

/**********************************************************
* @Description Cắt khoảng trắng ở đầu và cuối chuỗi
* @return Chuỗi đã cắt
**********************************************************/
string Validator::trim(const string& text) {
	const string WHITESPACE = " \t\r\n";

	size_t iBegin = text.find_first_not_of(WHITESPACE);
	if (iBegin == string::npos) {
		return "";
	}

	size_t iEnd = text.find_last_not_of(WHITESPACE);
	return text.substr(iBegin, iEnd - iBegin + 1);
}

/**********************************************************
* @Description Đổi chuỗi sang chữ thường
* @return Chuỗi chữ thường
**********************************************************/
string Validator::toLowerCase(const string& text) {
	string strResult = text;

	for (char& cChar : strResult) {
		cChar = static_cast<char>(tolower(static_cast<unsigned char>(cChar)));
	}

	return strResult;
}
