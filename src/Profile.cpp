#include "Profile.h"

#include "Validator.h"

using namespace std;

/**********************************************************
* @Description Khởi tạo hồ sơ rỗng
**********************************************************/
Profile::Profile() {
}

/**********************************************************
* @Description Khởi tạo hồ sơ cá nhân
* @attention Không kiểm tra dữ liệu, nơi gọi phải validate trước
* (dữ liệu đọc từ file đã được validate lúc ghi)
**********************************************************/
Profile::Profile(const string& name, const string& address, const string& phone, const string& email) {
	this->_strName = name;
	this->_strAddress = address;
	this->_strPhone = phone;
	this->_strEmail = email;
}

string Profile::getName() const {
	return this->_strName;
}

string Profile::getAddress() const {
	return this->_strAddress;
}

string Profile::getPhone() const {
	return this->_strPhone;
}

string Profile::getEmail() const {
	return this->_strEmail;
}

/**********************************************************
* @Description Kiểm tra và gán họ tên
* @return true nếu hợp lệ và đã gán
* @attention Trả về false thì giá trị cũ được giữ nguyên
**********************************************************/
bool Profile::setName(const string& name) {
	Validator validator;

	if (!validator.isValidText(name)) {
		return false;
	}

	this->_strName = name;
	return true;
}

/**********************************************************
* @Description Kiểm tra và gán địa chỉ
* @return true nếu hợp lệ và đã gán
* @attention Trả về false thì giá trị cũ được giữ nguyên
**********************************************************/
bool Profile::setAddress(const string& address) {
	Validator validator;

	if (!validator.isValidText(address)) {
		return false;
	}

	this->_strAddress = address;
	return true;
}

/**********************************************************
* @Description Kiểm tra và gán số điện thoại
* @return true nếu hợp lệ và đã gán
* @attention Trả về false thì giá trị cũ được giữ nguyên
**********************************************************/
bool Profile::setPhone(const string& phone) {
	Validator validator;

	if (!validator.isValidPhone(phone)) {
		return false;
	}

	this->_strPhone = phone;
	return true;
}

/**********************************************************
* @Description Kiểm tra và gán email
* @return true nếu hợp lệ và đã gán
* @attention Trả về false thì giá trị cũ được giữ nguyên
**********************************************************/
bool Profile::setEmail(const string& email) {
	Validator validator;

	if (!validator.isValidEmail(email)) {
		return false;
	}

	this->_strEmail = email;
	return true;
}
