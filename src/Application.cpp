#include "Application.h"

#include <iostream>
#include "Constants.h"

using namespace std;

const char* const MSG_CANCELLED = "Da huy thao tac";
const char* const MSG_HINT_CANCEL = "(De trong roi nhan Enter de huy thao tac)";
const char* const MSG_INVALID_CHOICE = "Lua chon khong hop le";
const char* const MSG_NOT_FOUND = "Tai khoan khong ton tai";
const char* const MSG_FILE_ERROR = "Khong ghi duoc file du lieu";
const char* const MSG_INVALID_TEXT = "Khong hop le (khong duoc de trong)";
const char* const MSG_INVALID_PHONE = "So dien thoai phai gom dung 10 chu so";
const char* const MSG_INVALID_EMAIL = "Email khong dung dinh dang (vi du: ten@tenmien.com)";
const char* const MSG_INVALID_USERNAME = "Username chi gom chu, so, dau _ va khong trung ten file he thong";
const char* const MSG_INVALID_PASSWORD = "Password khong duoc de trong";

/**********************************************************
* @Description Khởi tạo ứng dụng với hai danh sách tài khoản
**********************************************************/
Application::Application() : _admins(string(DATA_DIR) + ADMIN_FILE), _employees(string(DATA_DIR) + EMPLOYEE_FILE) {
}

/**********************************************************
* @Description Nạp dữ liệu từ file rồi lặp menu chính
* @attention Thoát khi người dùng chọn Thoat hoặc đăng nhập sai quá MAX_WRONG_TIME lần
**********************************************************/
void Application::run() {
	this->_console.enableColor();

	if (!this->_admins.load()) {
		this->_console.showMessage(string("Khong mo duoc file ") + ADMIN_FILE, COLOR_RED);
		return;
	}

	if (!this->_employees.load()) {
		this->_console.printNotice(string("Chua co file ") + EMPLOYEE_FILE + " - se tu tao khi them employee dau tien", COLOR_YELLOW);
		this->_console.sleep(DELAY_TIME);
	}

	bool bRunning = true;
	while (bRunning) {
		this->_console.clearScreen();
		this->_console.printHeader("QUAN LY NHAN SU");
		this->_console.printMenuItem("1. Dang nhap Admin", COLOR_GREEN);
		this->_console.printMenuItem("2. Dang nhap Employee", COLOR_GREEN);
		this->_console.printMenuItem("3. Thoat", COLOR_RED);

		char cChoice = this->_console.readChoice("Moi nhap: ");
		switch (cChoice) {
			case '1': {
				bRunning = this->loginAdmin();
				break;
			}
			case '2': {
				bRunning = this->loginEmployee();
				break;
			}
			case '3': {
				bRunning = false;
				break;
			}
			default: {
				this->_console.showMessage(MSG_INVALID_CHOICE, COLOR_RED);
				break;
			}
		}
	}
}

/**********************************************************
* @Description Đăng nhập admin, thành công thì mở menu admin
* @return false nếu nhập sai MAX_WRONG_TIME lần (thoát chương trình),
* true nếu đăng nhập xong và quay lại menu chính
**********************************************************/
bool Application::loginAdmin() {
	int iWrongTime = 0;

	while (iWrongTime < MAX_WRONG_TIME) {
		this->_console.clearScreen();
		this->_console.printBoxTitle("DANG NHAP ADMIN");
		cout << endl;

		string strUserName = this->_console.readLine("User : ");
		string strPassword = this->_console.readPassword("Pass : ");

		if (this->_admins.findLoginIndex(strUserName, strPassword) >= 0) {
			this->_console.printNotice("Dang nhap thanh cong!", COLOR_GREEN);
			this->_console.sleep(DELAY_TIME);
			this->adminMenu();
			return true;
		}

		iWrongTime++;
		this->_console.showMessage("Username hoac password sai (" + to_string(iWrongTime) + "/" + to_string(MAX_WRONG_TIME) + ")", COLOR_RED);
	}

	this->_console.showMessage("Dang nhap sai " + to_string(MAX_WRONG_TIME) + " lan - thoat chuong trinh", COLOR_RED);
	return false;
}

/**********************************************************
* @Description Đăng nhập employee, thành công thì mở menu employee
* @return false nếu nhập sai MAX_WRONG_TIME lần (thoát chương trình),
* true nếu đăng nhập xong và quay lại menu chính
* @attention Lần đầu đăng nhập (password mặc định) bắt buộc đổi password
**********************************************************/
bool Application::loginEmployee() {
	int iWrongTime = 0;

	while (iWrongTime < MAX_WRONG_TIME) {
		this->_console.clearScreen();
		this->_console.printBoxTitle("DANG NHAP EMPLOYEES");
		cout << endl;

		string strUserName = this->_console.readLine("User : ");
		string strPassword = this->_console.readPassword("Pass : ");

		int iIndex = this->_employees.findLoginIndex(strUserName, strPassword);
		if (iIndex >= 0) {
			this->_console.printNotice("Dang nhap thanh cong!", COLOR_GREEN);
			this->_console.sleep(DELAY_TIME);
			this->forceChangeDefaultPassword(iIndex);
			this->employeeMenu(iIndex);
			return true;
		}

		iWrongTime++;
		this->_console.showMessage("Username hoac password sai (" + to_string(iWrongTime) + "/" + to_string(MAX_WRONG_TIME) + ")", COLOR_RED);
	}

	this->_console.showMessage("Dang nhap sai " + to_string(MAX_WRONG_TIME) + " lan - thoat chuong trinh", COLOR_RED);
	return false;
}

/**********************************************************
* @Description Bắt buộc employee đổi password nếu đang dùng password mặc định
* @attention Lặp lại đến khi password khác password mặc định
**********************************************************/
void Application::forceChangeDefaultPassword(const int index) {
	while (this->_employees.getUser(index).getPassword() == DEFAULT_PASSWORD) {
		this->_console.clearScreen();
		this->_console.printHeader("DOI PASSWORD LAN DAU");
		this->_console.printNotice("Day la lan dang nhap dau tien - phai doi password moi", COLOR_YELLOW);

		this->changePassword(index);
	}
}

/**********************************************************
* @Description Hiển thị menu admin và gọi chức năng được chọn
**********************************************************/
void Application::adminMenu() {
	while (true) {
		this->_console.clearScreen();
		this->_console.printMenuTitle("MENU");
		this->_console.printMenuItem("1. Them Employee", COLOR_GREEN);
		this->_console.printMenuItem("2. Xoa Employee", COLOR_GREEN);
		this->_console.printMenuItem("3. Tim Employee", COLOR_GREEN);
		this->_console.printMenuItem("4. Cap nhat Employee", COLOR_GREEN);
		this->_console.printMenuItem("5. Hien thi thong tin Employee", COLOR_GREEN);
		this->_console.printMenuItem("6. Thoat!", COLOR_RED);
		this->_console.printMenuFooter();

		char cChoice = this->_console.readChoice("Moi nhap: ");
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
				this->_console.showMessage(MSG_INVALID_CHOICE, COLOR_RED);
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
	this->_console.clearScreen();
	this->_console.printHeader("THEM EMPLOYEE");
	this->_console.printNotice(MSG_HINT_CANCEL, COLOR_YELLOW);

	string strUserName;
	string strName;
	string strAddress;
	string strPhone;
	string strEmail;

	if (!this->inputUserName(strUserName)
		|| !this->inputText("Ho ten: ", strName)
		|| !this->inputText("Dia chi: ", strAddress)
		|| !this->inputPhone("So dien thoai: ", strPhone)
		|| !this->inputEmail("Email: ", strEmail)) {
		return;
	}

	User newEmployee(strName, strAddress, strPhone, strEmail, strUserName, DEFAULT_PASSWORD);
	if (!this->_employees.add(newEmployee)) {
		this->_console.showMessage(MSG_FILE_ERROR, COLOR_RED);
		return;
	}

	this->_console.showMessage(string("Them thanh cong - da cap nhat ") + EMPLOYEE_FILE + " va tao file " + strUserName + FILE_EXTENSION, COLOR_GREEN);
}

/**********************************************************
* @Description Xóa employee, cập nhật Employees.txt và xóa file [username].txt
* @attention Hủy nếu username không tồn tại
**********************************************************/
void Application::deleteEmployee() {
	this->_console.clearScreen();
	this->_console.printHeader("XOA EMPLOYEE");
	this->_console.printNotice(MSG_HINT_CANCEL, COLOR_YELLOW);

	string strUserName = this->_console.readLine("Username: ");
	if (strUserName.empty()) {
		this->_console.showMessage(MSG_CANCELLED, COLOR_YELLOW);
		return;
	}

	int iIndex = this->_employees.findIndex(strUserName);
	if (iIndex < 0) {
		this->_console.showMessage(MSG_NOT_FOUND, COLOR_RED);
		return;
	}

	if (!this->_employees.remove(iIndex)) {
		this->_console.showMessage(MSG_FILE_ERROR, COLOR_RED);
		return;
	}

	this->_console.showMessage(string("Xoa thanh cong - da cap nhat ") + EMPLOYEE_FILE + " va xoa file " + strUserName + FILE_EXTENSION, COLOR_GREEN);
}

/**********************************************************
* @Description Tìm employee theo username và hiển thị thông tin
* @attention Hủy nếu username không tồn tại
**********************************************************/
void Application::findEmployee() {
	this->_console.clearScreen();
	this->_console.printHeader("TIM EMPLOYEE");
	this->_console.printNotice(MSG_HINT_CANCEL, COLOR_YELLOW);

	string strUserName = this->_console.readLine("Username: ");
	if (strUserName.empty()) {
		this->_console.showMessage(MSG_CANCELLED, COLOR_YELLOW);
		return;
	}

	int iIndex = this->_employees.findIndex(strUserName);
	if (iIndex < 0) {
		this->_console.showMessage(MSG_NOT_FOUND, COLOR_RED);
		return;
	}

	cout << endl;
	this->_console.printBorder();
	cout << string(INSIDE_MENU_SPACE, ' ') << "Username: " << this->_employees.getUser(iIndex).getUserName() << endl;
	this->printProfile(this->_employees.getUser(iIndex));
	this->_console.printBorder();
	cout << endl;
	this->_console.pause();
}

/**********************************************************
* @Description Cập nhật thông tin employee, cho chọn thuộc tính muốn sửa
* @attention Mỗi lần sửa thành công sẽ ghi lại file [username].txt
**********************************************************/
void Application::updateEmployee() {
	this->_console.clearScreen();
	this->_console.printHeader("CAP NHAT EMPLOYEE");
	this->_console.printNotice(MSG_HINT_CANCEL, COLOR_YELLOW);

	string strUserName = this->_console.readLine("Username: ");
	if (strUserName.empty()) {
		this->_console.showMessage(MSG_CANCELLED, COLOR_YELLOW);
		return;
	}

	int iIndex = this->_employees.findIndex(strUserName);
	if (iIndex < 0) {
		this->_console.showMessage(MSG_NOT_FOUND, COLOR_RED);
		return;
	}

	User& employee = this->_employees.getUser(iIndex);
	string strValue;

	while (true) {
		this->_console.clearScreen();
		this->_console.printHeader("CAP NHAT: " + strUserName);
		this->_console.printMenuItem("1. Ho ten", COLOR_GREEN);
		this->_console.printMenuItem("2. Dia chi", COLOR_GREEN);
		this->_console.printMenuItem("3. So dien thoai", COLOR_GREEN);
		this->_console.printMenuItem("4. Email", COLOR_GREEN);
		this->_console.printMenuItem("5. Thoat", COLOR_RED);

		char cChoice = this->_console.readChoice("Lua chon: ");
		switch (cChoice) {
			case '1': {
				if (this->inputText("Ho ten moi: ", strValue)) {
					employee.setName(strValue);
					this->saveProfileChange(employee);
				}
				break;
			}
			case '2': {
				if (this->inputText("Dia chi moi: ", strValue)) {
					employee.setAddress(strValue);
					this->saveProfileChange(employee);
				}
				break;
			}
			case '3': {
				if (this->inputPhone("So dien thoai moi: ", strValue)) {
					employee.setPhone(strValue);
					this->saveProfileChange(employee);
				}
				break;
			}
			case '4': {
				if (this->inputEmail("Email moi: ", strValue)) {
					employee.setEmail(strValue);
					this->saveProfileChange(employee);
				}
				break;
			}
			case '5': {
				return;
			}
			default: {
				this->_console.showMessage(MSG_INVALID_CHOICE, COLOR_RED);
				break;
			}
		}
	}
}

/**********************************************************
* @Description Ghi hồ sơ employee ra file [username].txt và báo kết quả
**********************************************************/
void Application::saveProfileChange(const User& employee) const {
	if (!this->_employees.saveProfile(employee)) {
		this->_console.showMessage(MSG_FILE_ERROR, COLOR_RED);
		return;
	}

	this->_console.showMessage("Thay doi thanh cong - da ghi file " + employee.getUserName() + FILE_EXTENSION, COLOR_GREEN);
}

/**********************************************************
* @Description Hiển thị thông tin toàn bộ employee
**********************************************************/
void Application::printAllEmployees() const {
	this->_console.clearScreen();
	this->_console.printHeader("DANH SACH EMPLOYEE");

	if (this->_employees.getCount() == 0) {
		this->_console.printNotice("Danh sach trong", COLOR_YELLOW);
	}

	for (size_t iIndex = 0; iIndex < this->_employees.getCount(); iIndex++) {
		const User& employee = this->_employees.getUser(static_cast<int>(iIndex));

		this->_console.printBorder();
		cout << string(INSIDE_MENU_SPACE, ' ') << "Username: " << employee.getUserName() << endl;
		this->printProfile(employee);
	}

	this->_console.printBorder();
	cout << endl;
	this->_console.pause();
}

/**********************************************************
* @Description Hiển thị menu employee và gọi chức năng được chọn
**********************************************************/
void Application::employeeMenu(const int index) {
	while (true) {
		this->_console.clearScreen();
		this->_console.printMenuTitle("MENU EMPLOYEE");
		this->_console.printMenuItem("1. Xem thong tin tai khoan", COLOR_GREEN);
		this->_console.printMenuItem("2. Doi password", COLOR_GREEN);
		this->_console.printMenuItem("3. Thoat", COLOR_RED);
		this->_console.printMenuFooter();

		char cChoice = this->_console.readChoice("Moi nhap: ");
		switch (cChoice) {
			case '1': {
				this->viewAccount(index);
				break;
			}
			case '2': {
				this->_console.clearScreen();
				this->_console.printHeader("DOI PASSWORD");
				this->changePassword(index);
				break;
			}
			case '3': {
				return;
			}
			default: {
				this->_console.showMessage(MSG_INVALID_CHOICE, COLOR_RED);
				break;
			}
		}
	}
}

/**********************************************************
* @Description Hiển thị thông tin của employee đang đăng nhập
**********************************************************/
void Application::viewAccount(const int index) const {
	const User& employee = this->_employees.getUser(index);

	cout << endl;
	this->_console.printBorder();
	cout << string(INSIDE_MENU_SPACE, ' ') << "Username: " << employee.getUserName() << endl;
	this->printProfile(employee);
	this->_console.printBorder();
	cout << endl;
	this->_console.pause();
}

/**********************************************************
* @Description Đổi password của employee
* @attention Phải nhập đúng password cũ, nhập password mới 2 lần để xác nhận
* @attention Thành công thì ghi cập nhật Employees.txt, sai thì hủy
**********************************************************/
void Application::changePassword(const int index) {
	string strOldPassword = this->_console.readPassword("Nhap password cu: ");
	if (strOldPassword != this->_employees.getUser(index).getPassword()) {
		this->_console.showMessage("Password cu khong dung - huy doi password", COLOR_RED);
		return;
	}

	string strNewPassword = this->_console.readPassword("Nhap password moi: ");
	if (!this->_validator.isValidPassword(strNewPassword)) {
		this->_console.showMessage(MSG_INVALID_PASSWORD, COLOR_RED);
		return;
	}

	string strConfirmPassword = this->_console.readPassword("Nhap lai password moi: ");
	if (strNewPassword != strConfirmPassword) {
		this->_console.showMessage("Hai lan nhap khong khop - huy doi password", COLOR_RED);
		return;
	}

	if (!this->_employees.updatePassword(index, strNewPassword)) {
		this->_console.showMessage(MSG_FILE_ERROR, COLOR_RED);
		return;
	}

	this->_console.showMessage(string("Doi password thanh cong - da cap nhat ") + EMPLOYEE_FILE, COLOR_GREEN);
}

/**********************************************************
* @Description Nhập username mới cho employee
* @return false nếu người dùng hủy hoặc username đã tồn tại
* @attention Username sai định dạng thì báo lỗi và nhập lại
* @attention Kiểm tra trùng với cả admin lẫn employee
**********************************************************/
bool Application::inputUserName(string& userName) const {
	while (true) {
		string strInput = this->_console.readLine("Username: ");

		if (strInput.empty()) {
			this->_console.showMessage(MSG_CANCELLED, COLOR_YELLOW);
			return false;
		}

		if (!this->_validator.isValidUserName(strInput)) {
			this->_console.printNotice(MSG_INVALID_USERNAME, COLOR_RED);
			continue;
		}

		if (this->_employees.exists(strInput) || this->_admins.exists(strInput)) {
			this->_console.showMessage("Username da ton tai - khong them", COLOR_RED);
			return false;
		}

		userName = strInput;
		return true;
	}
}

/**********************************************************
* @Description Nhập họ tên hoặc địa chỉ
* @return true nếu nhập hợp lệ, false nếu người dùng để trống để hủy
* @attention Nhập sai thì báo lỗi và cho nhập lại
**********************************************************/
bool Application::inputText(const string& label, string& value) const {
	while (true) {
		string strInput = this->_console.readLine(label);

		if (strInput.empty()) {
			this->_console.showMessage(MSG_CANCELLED, COLOR_YELLOW);
			return false;
		}

		if (this->_validator.isValidText(strInput)) {
			value = strInput;
			return true;
		}

		this->_console.printNotice(MSG_INVALID_TEXT, COLOR_RED);
	}
}

/**********************************************************
* @Description Nhập số điện thoại
* @return true nếu nhập hợp lệ, false nếu người dùng để trống để hủy
* @attention Nhập sai thì báo lỗi và cho nhập lại
**********************************************************/
bool Application::inputPhone(const string& label, string& value) const {
	while (true) {
		string strInput = this->_console.readLine(label);

		if (strInput.empty()) {
			this->_console.showMessage(MSG_CANCELLED, COLOR_YELLOW);
			return false;
		}

		if (this->_validator.isValidPhone(strInput)) {
			value = strInput;
			return true;
		}

		this->_console.printNotice(MSG_INVALID_PHONE, COLOR_RED);
	}
}

/**********************************************************
* @Description Nhập địa chỉ email
* @return true nếu nhập hợp lệ, false nếu người dùng để trống để hủy
* @attention Nhập sai thì báo lỗi và cho nhập lại
**********************************************************/
bool Application::inputEmail(const string& label, string& value) const {
	while (true) {
		string strInput = this->_console.readLine(label);

		if (strInput.empty()) {
			this->_console.showMessage(MSG_CANCELLED, COLOR_YELLOW);
			return false;
		}

		if (this->_validator.isValidEmail(strInput)) {
			value = strInput;
			return true;
		}

		this->_console.printNotice(MSG_INVALID_EMAIL, COLOR_RED);
	}
}

/**********************************************************
* @Description In họ tên, địa chỉ, số điện thoại, email
**********************************************************/
void Application::printProfile(const Profile& profile) const {
	cout << string(INSIDE_MENU_SPACE, ' ') << "Ten: " << profile.getName() << endl;
	cout << string(INSIDE_MENU_SPACE, ' ') << "Dia chi: " << profile.getAddress() << endl;
	cout << string(INSIDE_MENU_SPACE, ' ') << "So dien thoai: " << profile.getPhone() << endl;
	cout << string(INSIDE_MENU_SPACE, ' ') << "Email: " << profile.getEmail() << endl;
}
