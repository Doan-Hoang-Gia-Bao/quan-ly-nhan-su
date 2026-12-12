#include "Application.h"

#include <iostream>
#include "Console.h"
#include "Constants.h"
#include "Validator.h"

using namespace std;

namespace {
const char* const MSG_CANCELLED = "Da huy thao tac";
const char* const MSG_HINT_CANCEL = "(De trong roi nhan Enter de huy thao tac)";
const char* const MSG_INVALID_CHOICE = "Lua chon khong hop le";
const char* const MSG_NOT_FOUND = "Tai khoan khong ton tai";
const char* const MSG_FILE_ERROR = "Khong ghi duoc file du lieu";
const char* const MSG_INVALID_NAME = "Khong hop le (khong de trong, toi da 100 ky tu)";
const char* const MSG_INVALID_PHONE = "So dien thoai phai gom dung 10 chu so";
const char* const MSG_INVALID_EMAIL = "Email khong dung dinh dang (vi du: ten@tenmien.com)";
const char* const MSG_INVALID_USERNAME = "Username chi gom chu, so, dau _ (toi da 30 ky tu) va khong trung ten file he thong";
const char* const MSG_INVALID_PASSWORD = "Password phai tu 6 den 32 ky tu, khong co khoang trang va khac password mac dinh";
}

/**********************************************************
* @Description Khởi tạo ứng dụng với hai danh sách tài khoản
**********************************************************/
Application::Application() : _admins(ADMIN_FILE), _employees(EMPLOYEE_FILE) {
}

/**********************************************************
* @Description Nạp dữ liệu từ file rồi lặp menu chính
* @attention Thoát khi người dùng chọn Thoat hoặc đăng nhập sai quá MAX_WRONG_TIME lần
**********************************************************/
void Application::run() {
	Console::enableColor();

	if (!this->_admins.load()) {
		Console::showMessage(string("Khong mo duoc file ") + ADMIN_FILE, COLOR_RED);
		return;
	}

	if (!this->_employees.load()) {
		Console::printNotice(string("Chua co file ") + EMPLOYEE_FILE + " - se tu tao khi them employee dau tien", COLOR_YELLOW);
		Console::sleep(DELAY_TIME);
	}

	bool bRunning = true;
	while (bRunning) {
		Console::clearScreen();
		Console::printHeader("QUAN LY NHAN SU");
		Console::printMenuItem("1. Dang nhap", COLOR_GREEN);
		Console::printMenuItem("2. Thoat", COLOR_RED);

		char cChoice = Console::readChoice("Moi nhap: ");
		switch (cChoice) {
			case '1': {
				bRunning = this->login();
				break;
			}
			case '2': {
				bRunning = false;
				break;
			}
			default: {
				Console::showMessage(MSG_INVALID_CHOICE, COLOR_RED);
				break;
			}
		}
	}
}

/**********************************************************
* @Description Đăng nhập, tự nhận ra admin hay employee rồi mở menu tương ứng
* @return false nếu nhập sai MAX_WRONG_TIME lần (thoát chương trình),
* true nếu đăng nhập xong và quay lại menu chính
**********************************************************/
bool Application::login() {
	int iWrongTime = 0;

	while (iWrongTime < MAX_WRONG_TIME) {
		Console::clearScreen();
		Console::printHeader("DANG NHAP");
		cout << endl;

		string strUserName = Console::readLine("User : ");
		string strPassword = Console::readPassword("Pass : ");

		int iAdminIndex = this->_admins.findLoginIndex(strUserName, strPassword);
		if (iAdminIndex >= 0) {
			Console::printNotice("Dang nhap thanh cong! (Admin)", COLOR_GREEN);
			Console::sleep(DELAY_TIME);
			this->adminMenu();
			return true;
		}

		int iEmployeeIndex = this->_employees.findLoginIndex(strUserName, strPassword);
		if (iEmployeeIndex >= 0) {
			Console::printNotice("Dang nhap thanh cong! (Employee)", COLOR_GREEN);
			Console::sleep(DELAY_TIME);

			if (this->forceChangeDefaultPassword(iEmployeeIndex)) {
				this->employeeMenu(iEmployeeIndex);
			}
			return true;
		}

		iWrongTime++;
		Console::showMessage("Username hoac password sai (" + to_string(iWrongTime) + "/" + to_string(MAX_WRONG_TIME) + ")", COLOR_RED);
	}

	Console::showMessage("Dang nhap sai " + to_string(MAX_WRONG_TIME) + " lan - thoat chuong trinh", COLOR_RED);
	return false;
}

/**********************************************************
* @Description Bắt buộc employee đổi password nếu đang dùng password mặc định
* @return false nếu không ghi được file (không cho vào menu), ngược lại true
* @attention Lặp lại đến khi đổi thành công
**********************************************************/
bool Application::forceChangeDefaultPassword(const int index) {
	while (this->_employees.getUser(index).getPassword() == DEFAULT_PASSWORD) {
		Console::clearScreen();
		Console::printHeader("DOI PASSWORD LAN DAU");
		Console::printNotice("Day la lan dang nhap dau tien - phai doi password moi", COLOR_YELLOW);

		if (this->changePassword(index, true) == CHANGE_FILE_ERROR) {
			return false;
		}
	}

	return true;
}

/**********************************************************
* @Description Hiển thị menu admin và gọi chức năng được chọn
**********************************************************/
void Application::adminMenu() {
	while (true) {
		Console::clearScreen();
		Console::printHeader("MENU ADMIN");
		Console::printMenuItem("1. Them Employee", COLOR_GREEN);
		Console::printMenuItem("2. Xoa Employee", COLOR_GREEN);
		Console::printMenuItem("3. Tim Employee", COLOR_GREEN);
		Console::printMenuItem("4. Cap nhat Employee", COLOR_GREEN);
		Console::printMenuItem("5. Hien thi thong tin Employee", COLOR_GREEN);
		Console::printMenuItem("6. Thoat!", COLOR_RED);

		char cChoice = Console::readChoice("Moi nhap: ");
		switch (cChoice) {
			case '1': {
				this->addEmployee();
				break;
			}
			case '2': {
				this->deleteEmployee();
				break;
			}
			case '3': {
				this->findEmployee();
				break;
			}
			case '4': {
				this->updateEmployee();
				break;
			}
			case '5': {
				this->printAllEmployees();
				break;
			}
			case '6': {
				return;
			}
			default: {
				Console::showMessage(MSG_INVALID_CHOICE, COLOR_RED);
				break;
			}
		}
	}
}

/**********************************************************
* @Description Thêm employee mới và ghi file Employees.txt, [username].txt
* @attention Hủy nếu username trùng hoặc người dùng để trống một thông tin
* @attention Password mặc định là DEFAULT_PASSWORD
**********************************************************/
void Application::addEmployee() {
	Console::clearScreen();
	Console::printHeader("THEM EMPLOYEE");
	Console::printNotice(MSG_HINT_CANCEL, COLOR_YELLOW);

	string strUserName;
	string strName;
	string strAddress;
	string strPhone;
	string strEmail;

	if (!this->inputUserName(strUserName)
		|| !Application::inputField("Ho ten: ", Validator::isValidText, MSG_INVALID_NAME, strName)
		|| !Application::inputField("Dia chi: ", Validator::isValidText, MSG_INVALID_NAME, strAddress)
		|| !Application::inputField("So dien thoai: ", Validator::isValidPhone, MSG_INVALID_PHONE, strPhone)
		|| !Application::inputField("Email: ", Validator::isValidEmail, MSG_INVALID_EMAIL, strEmail)) {
		return;
	}

	User newEmployee(strName, strAddress, strPhone, strEmail, strUserName, DEFAULT_PASSWORD);
	if (!this->_employees.add(newEmployee)) {
		Console::showMessage(MSG_FILE_ERROR, COLOR_RED);
		return;
	}

	Console::showMessage(string("Them thanh cong - da cap nhat ") + EMPLOYEE_FILE + " va tao file " + strUserName + FILE_EXTENSION, COLOR_GREEN);
}

/**********************************************************
* @Description Xóa employee, cập nhật Employees.txt và xóa file [username].txt
* @attention Hủy nếu username không tồn tại
**********************************************************/
void Application::deleteEmployee() {
	Console::clearScreen();
	Console::printHeader("XOA EMPLOYEE");
	Console::printNotice(MSG_HINT_CANCEL, COLOR_YELLOW);

	string strUserName = Console::readLine("Username: ");
	if (strUserName.empty()) {
		Console::showMessage(MSG_CANCELLED, COLOR_YELLOW);
		return;
	}

	int iIndex = this->_employees.findIndex(strUserName);
	if (iIndex < 0) {
		Console::showMessage(MSG_NOT_FOUND, COLOR_RED);
		return;
	}

	if (!this->_employees.remove(iIndex)) {
		Console::showMessage(MSG_FILE_ERROR, COLOR_RED);
		return;
	}

	Console::showMessage(string("Xoa thanh cong - da cap nhat ") + EMPLOYEE_FILE + " va xoa file " + strUserName + FILE_EXTENSION, COLOR_GREEN);
}

/**********************************************************
* @Description Tìm employee theo username và hiển thị thông tin
* @attention Hủy nếu username không tồn tại
**********************************************************/
void Application::findEmployee() {
	Console::clearScreen();
	Console::printHeader("TIM EMPLOYEE");
	Console::printNotice(MSG_HINT_CANCEL, COLOR_YELLOW);

	string strUserName = Console::readLine("Username: ");
	if (strUserName.empty()) {
		Console::showMessage(MSG_CANCELLED, COLOR_YELLOW);
		return;
	}

	int iIndex = this->_employees.findIndex(strUserName);
	if (iIndex < 0) {
		Console::showMessage(MSG_NOT_FOUND, COLOR_RED);
		return;
	}

	cout << endl;
	Console::printBorder();
	cout << string(INSIDE_MENU_SPACE, ' ') << "Username: " << this->_employees.getUser(iIndex).getUserName() << endl;
	Application::printProfile(this->_employees.getUser(iIndex));
	Console::printBorder();
	cout << endl;
	Console::pause();
}

/**********************************************************
* @Description Cập nhật thông tin employee, cho chọn thuộc tính muốn sửa
* @attention Mỗi lần sửa thành công sẽ ghi lại file [username].txt
**********************************************************/
void Application::updateEmployee() {
	Console::clearScreen();
	Console::printHeader("CAP NHAT EMPLOYEE");
	Console::printNotice(MSG_HINT_CANCEL, COLOR_YELLOW);

	string strUserName = Console::readLine("Username: ");
	if (strUserName.empty()) {
		Console::showMessage(MSG_CANCELLED, COLOR_YELLOW);
		return;
	}

	int iIndex = this->_employees.findIndex(strUserName);
	if (iIndex < 0) {
		Console::showMessage(MSG_NOT_FOUND, COLOR_RED);
		return;
	}

	while (true) {
		Console::clearScreen();
		Console::printHeader("CAP NHAT: " + strUserName);
		Console::printMenuItem("1. Ho ten", COLOR_GREEN);
		Console::printMenuItem("2. Dia chi", COLOR_GREEN);
		Console::printMenuItem("3. So dien thoai", COLOR_GREEN);
		Console::printMenuItem("4. Email", COLOR_GREEN);
		Console::printMenuItem("5. Thoat", COLOR_RED);

		char cChoice = Console::readChoice("Lua chon: ");
		switch (cChoice) {
			case '1': {
				this->updateField(iIndex, FIELD_NAME);
				break;
			}
			case '2': {
				this->updateField(iIndex, FIELD_ADDRESS);
				break;
			}
			case '3': {
				this->updateField(iIndex, FIELD_PHONE);
				break;
			}
			case '4': {
				this->updateField(iIndex, FIELD_EMAIL);
				break;
			}
			case '5': {
				return;
			}
			default: {
				Console::showMessage(MSG_INVALID_CHOICE, COLOR_RED);
				break;
			}
		}
	}
}

/**********************************************************
* @Description Nhập giá trị mới cho một thuộc tính của employee và ghi file hồ sơ
* @attention Ghi file thất bại thì giá trị cũ được khôi phục
**********************************************************/
void Application::updateField(const int index, const ProfileField field) {
	User& employee = this->_employees.getUser(index);
	const User backup = employee;

	string strValue;
	bool bAssigned = false;

	switch (field) {
		case FIELD_NAME: {
			if (!Application::inputField("Ho ten moi: ", Validator::isValidText, MSG_INVALID_NAME, strValue)) {
				return;
			}
			bAssigned = employee.setName(strValue);
			break;
		}
		case FIELD_ADDRESS: {
			if (!Application::inputField("Dia chi moi: ", Validator::isValidText, MSG_INVALID_NAME, strValue)) {
				return;
			}
			bAssigned = employee.setAddress(strValue);
			break;
		}
		case FIELD_PHONE: {
			if (!Application::inputField("So dien thoai moi: ", Validator::isValidPhone, MSG_INVALID_PHONE, strValue)) {
				return;
			}
			bAssigned = employee.setPhone(strValue);
			break;
		}
		case FIELD_EMAIL: {
			if (!Application::inputField("Email moi: ", Validator::isValidEmail, MSG_INVALID_EMAIL, strValue)) {
				return;
			}
			bAssigned = employee.setEmail(strValue);
			break;
		}
		default: {
			return;
		}
	}

	if (!bAssigned || !this->_employees.saveProfile(employee)) {
		employee = backup;
		Console::showMessage(MSG_FILE_ERROR, COLOR_RED);
		return;
	}

	Console::showMessage("Thay doi thanh cong - da ghi file " + employee.getUserName() + FILE_EXTENSION, COLOR_GREEN);
}

/**********************************************************
* @Description Hiển thị thông tin toàn bộ employee
**********************************************************/
void Application::printAllEmployees() const {
	Console::clearScreen();
	Console::printHeader("DANH SACH EMPLOYEE");

	if (this->_employees.getCount() == 0) {
		Console::printNotice("Danh sach trong", COLOR_YELLOW);
	}

	for (size_t iIndex = 0; iIndex < this->_employees.getCount(); iIndex++) {
		const User& employee = this->_employees.getUser(static_cast<int>(iIndex));

		Console::printBorder();
		cout << string(INSIDE_MENU_SPACE, ' ') << "Username: " << employee.getUserName() << endl;
		Application::printProfile(employee);
	}

	Console::printBorder();
	cout << endl;
	Console::pause();
}

/**********************************************************
* @Description Hiển thị menu employee và gọi chức năng được chọn
**********************************************************/
void Application::employeeMenu(const int index) {
	while (true) {
		Console::clearScreen();
		Console::printHeader("MENU EMPLOYEE");
		Console::printMenuItem("1. Xem thong tin tai khoan", COLOR_GREEN);
		Console::printMenuItem("2. Doi password", COLOR_GREEN);
		Console::printMenuItem("3. Thoat", COLOR_RED);

		char cChoice = Console::readChoice("Moi nhap: ");
		switch (cChoice) {
			case '1': {
				this->viewAccount(index);
				break;
			}
			case '2': {
				this->changePassword(index, false);
				break;
			}
			case '3': {
				return;
			}
			default: {
				Console::showMessage(MSG_INVALID_CHOICE, COLOR_RED);
				break;
			}
		}
	}
}

/**********************************************************
* @Description Hiển thị thông tin employee đọc từ file [username].txt
* @attention Báo lỗi nếu không đọc được file
**********************************************************/
void Application::viewAccount(const int index) const {
	string strUserName = this->_employees.getUser(index).getUserName();
	Profile profile;

	if (!this->_employees.readProfile(strUserName, profile)) {
		Console::showMessage("Khong doc duoc file " + strUserName + FILE_EXTENSION, COLOR_RED);
		return;
	}

	cout << endl;
	Console::printBorder();
	cout << string(INSIDE_MENU_SPACE, ' ') << "Username: " << strUserName << endl;
	Application::printProfile(profile);
	Console::printBorder();
	cout << endl;
	Console::pause();
}

/**********************************************************
* @Description Đổi password của employee
* @return CHANGE_SUCCESS nếu đổi được, CHANGE_CANCELLED nếu nhập sai/hủy,
* CHANGE_FILE_ERROR nếu không ghi được file
* @attention forced = true (đăng nhập lần đầu) thì không hỏi password cũ
* @attention Nhập password mới 2 lần để xác nhận, ghi cập nhật Employees.txt
**********************************************************/
ChangeResult Application::changePassword(const int index, const bool forced) {
	if (!forced) {
		Console::clearScreen();
		Console::printHeader("DOI PASSWORD");

		string strOldPassword = Console::readPassword("Nhap password cu: ");
		if (strOldPassword != this->_employees.getUser(index).getPassword()) {
			Console::showMessage("Password cu khong dung - huy doi password", COLOR_RED);
			return CHANGE_CANCELLED;
		}
	}

	string strNewPassword = Console::readPassword("Nhap password moi: ");
	if (!Validator::isValidPassword(strNewPassword)) {
		Console::showMessage(MSG_INVALID_PASSWORD, COLOR_RED);
		return CHANGE_CANCELLED;
	}

	string strConfirmPassword = Console::readPassword("Nhap lai password moi: ");
	if (strNewPassword != strConfirmPassword) {
		Console::showMessage("Hai lan nhap khong khop - huy doi password", COLOR_RED);
		return CHANGE_CANCELLED;
	}

	if (!this->_employees.updatePassword(index, strNewPassword)) {
		Console::showMessage(MSG_FILE_ERROR, COLOR_RED);
		return CHANGE_FILE_ERROR;
	}

	Console::showMessage(string("Doi password thanh cong - da cap nhat ") + EMPLOYEE_FILE, COLOR_GREEN);
	return CHANGE_SUCCESS;
}

/**********************************************************
* @Description Nhập username mới cho employee
* @return false nếu người dùng hủy hoặc username đã tồn tại
* @attention Username sai định dạng thì báo lỗi và nhập lại
* @attention Kiểm tra trùng với cả admin lẫn employee
**********************************************************/
bool Application::inputUserName(string& userName) const {
	while (true) {
		string strInput = Console::readLine("Username: ");

		if (strInput.empty()) {
			Console::showMessage(MSG_CANCELLED, COLOR_YELLOW);
			return false;
		}

		if (!Validator::isValidUserName(strInput)) {
			Console::printNotice(MSG_INVALID_USERNAME, COLOR_RED);
			continue;
		}

		if (this->_employees.exists(strInput) || this->_admins.exists(strInput)) {
			Console::showMessage("Username da ton tai - khong them", COLOR_RED);
			return false;
		}

		userName = strInput;
		return true;
	}
}

/**********************************************************
* @Description Nhập một thông tin và kiểm tra bằng hàm validator
* @return true nếu nhập hợp lệ, false nếu người dùng để trống để hủy
* @attention Nhập sai thì báo lỗi và cho nhập lại
**********************************************************/
bool Application::inputField(const string& label, bool (*pValidator)(const string&),
	const string& errorMessage, string& value) {
	while (true) {
		string strInput = Console::readLine(label);

		if (strInput.empty()) {
			Console::showMessage(MSG_CANCELLED, COLOR_YELLOW);
			return false;
		}

		if (pValidator(strInput)) {
			value = strInput;
			return true;
		}

		Console::printNotice(errorMessage, COLOR_RED);
	}
}

/**********************************************************
* @Description In họ tên, địa chỉ, số điện thoại, email
**********************************************************/
void Application::printProfile(const Profile& profile) {
	cout << string(INSIDE_MENU_SPACE, ' ') << "Ten: " << profile.getName() << endl;
	cout << string(INSIDE_MENU_SPACE, ' ') << "Dia chi: " << profile.getAddress() << endl;
	cout << string(INSIDE_MENU_SPACE, ' ') << "So dien thoai: " << profile.getPhone() << endl;
	cout << string(INSIDE_MENU_SPACE, ' ') << "Email: " << profile.getEmail() << endl;
}
