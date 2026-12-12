#include "User.h"

#include "Validator.h"

using namespace std;

/**********************************************************
* @Description Khởi tạo tài khoản gồm hồ sơ cá nhân, username và password
* @attention Không kiểm tra dữ liệu, nơi gọi phải validate trước
**********************************************************/
User::User(const string& name, const string& address, const string& phone, const string& email,
	const string& userName, const string& password)
	: Profile(name, address, phone, email) {
	this->_strUserName = userName;
	this->_strPassword = password;
}

string User::getUserName() const {
	return this->_strUserName;
}

string User::getPassword() const {
	return this->_strPassword;
}

/**********************************************************
* @Description Kiểm tra và gán password mới
* @return true nếu hợp lệ và đã gán
* @attention Trả về false thì giá trị cũ được giữ nguyên
**********************************************************/
bool User::setPassword(const string& password) {
	Validator validator;

	if (!validator.isValidPassword(password)) {
		return false;
	}

	this->_strPassword = password;
	return true;
}
