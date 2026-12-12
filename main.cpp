#include <iostream>   // cout, cin, endl
#include <string>     // string
#include <vector>     // vector
#include <fstream>    // ifstream, ofstream
#include <limits>     // numeric_limits
#include <cstdio>     // remove()
#include <cctype>     // isdigit()
#include <conio.h>    // _getch()
#include <windows.h>  // Sleep()

#define RESET   "\033[0m"
#define BRED    "\033[91m"
#define BGREEN  "\033[92m"
#define BYELLOW "\033[93m"
#define BBLUE   "\033[94m"
#define BCYAN   "\033[96m"

using namespace std;

// Hang so he thong
const int MAX_WRONG_TIME = 3;
const size_t PHONE_LENGTH = 10;
const int DELAY_TIME = 1000;

// Hang so can le giao dien
const int INSIDE_MENU_SPACE = 37;       //các option + thao tác trong menu
const int HEADER_SPACE = 42;            //cho tiêu đề
const int BORDER_HEADER_SPACE = 34;     //Viền ==
const int NOTICE_SPACE = 30;            //Thông báo khi hoàn thành thao tác
const string INVALID_PHONE_EMAIL = "0";        //Số điện thoại/Email không hợp lệ

// class
class Profile {
public:
	/***********************************************************************
	* @Description Khởi tạo hồ sơ cá nhân
	* @attention Số điện thoại hoặc email không hợp lệ sẽ được gán INVALID_PHONE_EMAIL
	***********************************************************************/
	Profile(const string& name, const string& address, const string& phone, const string& email) {
		this->_strName = name;
		this->_strAddress = address;

		if (!this->setPhone(phone)) {
			this->_strPhone = INVALID_PHONE_EMAIL;
		}

		if (!this->setEmail(email)) {
			this->_strEmail = INVALID_PHONE_EMAIL;
		}
	}

	/***********************************************************************
	* @Description Lấy họ tên
	* @return Họ tên
	***********************************************************************/
	string getName() const {
		return this->_strName;
	}

	/***********************************************************************
	* @Description Lấy địa chỉ
	* @return Địa chỉ
	***********************************************************************/
	string getAddress() const {
		return this->_strAddress;
	}

	/***********************************************************************
	* @Description Lấy số điện thoại
	* @return Số điện thoại
	***********************************************************************/
	string getPhone() const {
		return this->_strPhone;
	}

	/***********************************************************************
	* @Description Lấy email
	* @return Email
	***********************************************************************/
	string getEmail() const {
		return this->_strEmail;
	}

	/***********************************************************************
	* @Description Gán họ tên mới
	***********************************************************************/
	void setName(const string& name) {
		this->_strName = name;
	}

	/***********************************************************************
	* @Description Gán địa chỉ mới
	***********************************************************************/
	void setAddress(const string& address) {
		this->_strAddress = address;
	}

	/***********************************************************************
	* @Description Kiểm tra và gán số điện thoại
	* @return true nếu hợp lệ và đã gán, false nếu không hợp lệ
	* @attention Số điện thoại phải đủ PHONE_LENGTH chữ số
	* @attention Trả về false thì giá trị cũ được giữ nguyên
	***********************************************************************/
	bool setPhone(const string& phone) {
		if (phone.length() != PHONE_LENGTH) {
			return false;
		}

		for (char cDigit : phone) {
			if (!isdigit(cDigit)) {
				return false;
			}
		}

		this->_strPhone = phone;
		return true;
	}

	/***********************************************************************
	* @Description Kiểm tra và gán email
	* @return true nếu hợp lệ và đã gán, false nếu không hợp lệ
	* @attention Email phải kết thúc bằng @gmail.com và có ít nhất một ký tự phía trước
	* @attention Trả về false thì giá trị cũ được giữ nguyên
	***********************************************************************/
	bool setEmail(const string& email) {
		const string GMAIL = "@gmail.com";

		// Kiểm tra length để tránh trường hợp email chỉ có @gmail.com
		if (email.length() <= GMAIL.length()) {
			return false;
		}

		// Lấy phần đuôi của email và so sánh với @gmail.com
		for (int i = email.size() - GMAIL.size(); i < email.size(); i++) {
			if (email[i] != GMAIL[i + GMAIL.size() - email.size()]) {
				return false;
			}
		}

		this->_strEmail = email;
		return true;
	}

private:
	string _strName;
	string _strAddress;
	string _strPhone;
	string _strEmail;
};

class User : public Profile {
public:
	/***********************************************************************
	* @Description Khởi tạo tài khoản gồm hồ sơ cá nhân, tên đăng nhập và PIN
	***********************************************************************/
	User(const string& name, const string& address, const string& phone, const string& email, const string& userName, const string& pin)
		: Profile(name, address, phone, email) {
		this->_strUserName = userName;
		this->_strPin = pin;
	}

	/***********************************************************************
	* @Description Lấy tên đăng nhập
	* @return Tên đăng nhập
	***********************************************************************/
	string getUserName() const {
		return this->_strUserName;
	}

	/***********************************************************************
	* @Description Lấy mã PIN
	* @return Mã PIN
	***********************************************************************/
	string getPIN() const {
		return this->_strPin;
	}

	/***********************************************************************
	* @Description Gán mã PIN mới
	***********************************************************************/
	void setPIN(const string& pin) {
		this->_strPin = pin;
	}

private:
	string _strUserName;
	string _strPin;
};

/***********************************************************************
* setup
* @Description In tiêu đề có viền ở giữa màn hình
***********************************************************************/
void printHeader(const string& title) {
	cout << endl;

	cout << BCYAN
		<< string(BORDER_HEADER_SPACE, ' ')
		<< string(32, '=')
		<< endl;

	cout << string(HEADER_SPACE, ' ')
		<< title
		<< endl;

	cout << string(BORDER_HEADER_SPACE, ' ')
		<< string(32, '=')
		<< RESET
		<< endl;
}

/***********************************************************************
* @Description In một dòng viền dấu * trong menu
***********************************************************************/
void printBorder() {
	cout << BCYAN;
	cout << string(INSIDE_MENU_SPACE, ' ');
	cout << string(24, '*');
	cout << RESET << endl;
}

/***********************************************************************
* @Description Nhập mật khẩu từ bàn phím, hiển thị dấu * thay cho ký tự
* @return Chuỗi mật khẩu đã nhập
* @attention Kết thúc khi người dùng nhấn Enter
* @attention Hỗ trợ xóa ký tự bằng phím Backspace
***********************************************************************/
string inputPassword() {
	string strPassword;
	char cKey = ' ';

	while ((cKey = _getch()) != '\r') {
		if (cKey == '\b') {
			if (!strPassword.empty()) {
				strPassword.pop_back();
				cout << "\b \b";
			}
		} else {
			strPassword += cKey;
			cout << '*';
		}
	}

	cout << endl;
	return strPassword;
}

/***********************************************************************
* @Description Xóa màn hình và đưa con trỏ về đầu
***********************************************************************/
void clearScreen() {
	cout << "\033[2J\033[H";   // xóa màn hình + đưa con trỏ về đầu
}

/***********************************************************************
* @Description Hiện thông báo và chờ người dùng nhấn Enter
* @attention Xóa phần thừa trong bộ đệm nhập trước khi chờ
***********************************************************************/
void pauseScreen() {
	cout << "Nhan Enter de tiep tuc...";
	cin.ignore(numeric_limits<streamsize>::max(), '\n');  // bỏ phần thừa trong bộ đệm
	cin.get();                                            // chờ Enter
}

// ===== Biến lưu trữ thông tin =====
vector<User> g_vecAdmin;
vector<User> g_vecEmployees;

// ===== Hàm phụ trợ dùng cả bài =====
void printHeader(const string& title);
void printBorder();
string inputPassword();
void clearScreen();
void pauseScreen();
void printProfile(const int index);

template<typename T>
int findUserIndex(const vector<T>& users, const string& userName);

template<typename T>
bool checkLogin(const vector<T>& users, const string& userName, const string& pin);

void saveProfile(const User& employee);
void saveEmployees();
Profile loadProfile(const string& userName);
vector<User> loadUsers(const string& fileName);

// ===== Chọn role =====
void selectRole();

// ===== Đăng nhập admin =====
void adminLogin();

// ===== Lệnh admin =====
void adminMenu();
void addEmployee();        // 1 Thêm nhân viên
void deleteEmployee();     // 2 Xóa nhân viên
void findEmployee();       // 3 Tìm và in thông tin nhân viên
void updateEmployee();     // 4 Cập nhật thông tin nhân viên
void printAllEmployees();  // 5 In thông tin tất cả nhân viên

// ===== Đăng nhập employee =====
void employeeLogin();

// ===== Lệnh employee =====
void employeeMenu(const int index);
void changePIN(const int index);


/***********************************************************************
* MENU CHỌN ĐĂNG NHẬP
* @Description Hiển thị menu chọn vai trò Admin hoặc Employee
* @attention Nhập lựa chọn khác 1 và 2 thì thoát khỏi hàm
***********************************************************************/
void selectRole() {
	while (true) {
		clearScreen();
		cout << string(HEADER_SPACE, ' ') << endl;
		cout << endl << string(INSIDE_MENU_SPACE, ' ') << "1. Admin";
		cout << endl << string(INSIDE_MENU_SPACE, ' ') << "2. Employee" << endl;
		cout << string(INSIDE_MENU_SPACE, ' ') << "Chon : ";

		char cChoice = '3';
		cin >> cChoice;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		switch (cChoice) {
			case '1': {
				adminLogin();
				break;
			}
			case '2': {
				employeeLogin();
				break;
			}
			default: {
				return;
			}
		}
	}
}

/***********************************************************************
* ĐĂNG NHẬP
* @Description Đăng nhập tài khoản admin và mở menu admin khi đăng nhập thành công
* @attention Nhập sai quá MAX_WRONG_TIME lần thì thoát khỏi hàm
***********************************************************************/
void adminLogin() {
	int iWrongTime = 0;

	while (iWrongTime < MAX_WRONG_TIME) {
		clearScreen();
		printHeader("DANG NHAP ADMIN");
		cout << endl;

		// Tren in thong bao, duoi in login
		cout << BBLUE << string(INSIDE_MENU_SPACE, ' ') << "User : " << RESET;
		string strUserName;
		cin >> strUserName;

		cout << BBLUE << string(INSIDE_MENU_SPACE, ' ') << "PIN  : " << RESET;
		string strPin = inputPassword();
		cout << "\n\n";

		if (checkLogin(g_vecAdmin, strUserName, strPin)) {
			cout << BGREEN << string(NOTICE_SPACE + 10, ' ') << "Dang nhap thanh cong!" << RESET;
			Sleep(DELAY_TIME);
			adminMenu();
			return;
		}

		cout << BRED << "\n" << string(NOTICE_SPACE, ' ') << "Tai khoan sai hoac khong ton tai - " << RESET;
		pauseScreen();
		iWrongTime++;
	}
}

/***********************************************************************
* Hàm bổ trợ cho cả file
* @Description In thông tin cá nhân của nhân viên tại vị trí index
* @attention index phải nằm trong phạm vi của g_vecEmployees
***********************************************************************/
void printProfile(const int index) {
	cout << string(INSIDE_MENU_SPACE, ' ')  << "Ten: " << g_vecEmployees[index].getName() << endl;
	cout << string(INSIDE_MENU_SPACE, ' ')  << "Dia chi: " << g_vecEmployees[index].getAddress() << endl;
	cout << string(INSIDE_MENU_SPACE, ' ')  << "So dien thoai: " << g_vecEmployees[index].getPhone() << endl;
	cout << string(INSIDE_MENU_SPACE, ' ')  << "Email: " << g_vecEmployees[index].getEmail() << endl;
}

/***********************************************************************
* Bổ trợ cho Employee
* @Description Đăng nhập tài khoản nhân viên và mở menu nhân viên khi đăng nhập thành công
* @attention Nhập sai quá MAX_WRONG_TIME lần thì thoát khỏi hàm
* @attention Nếu PIN còn là mặc định thì bắt buộc đổi trước khi vào menu
* @attention Không dùng checkLogin vì cần lấy index để dùng tiếp
***********************************************************************/
void employeeLogin() {
	int iWrongTime = 0;

	while (iWrongTime < MAX_WRONG_TIME) {
		clearScreen();
		printHeader("DANG NHAP NHAN VIEN");
		cout << endl;

		// Tren in thong bao, duoi in login
		cout << BBLUE << string(INSIDE_MENU_SPACE, ' ') << "User : " << RESET;
		string strUserName;
		cin >> strUserName;

		cout << BBLUE << string(INSIDE_MENU_SPACE, ' ') << "PIN  : " << RESET;
		string strPin = inputPassword();
		cout << "\n\n";

		// Kiem tra mật khẩu
		//Không dùng lại hàm checkLogin tránh duyệt qua 2 lần để lấy index
		int iIndex = findUserIndex(g_vecEmployees, strUserName);

		if (iIndex >= 0 && strPin == g_vecEmployees[iIndex].getPIN()) {
			cout << BGREEN << string(NOTICE_SPACE + 10, ' ') << "Dang nhap thanh cong!" << RESET;
			Sleep(DELAY_TIME);

			while (g_vecEmployees[iIndex].getPIN() == "111111") {
				clearScreen();
				cout << BYELLOW << string(NOTICE_SPACE, ' ') << "Vui long doi mat khau khac mat khau mac dinh" << RESET << endl;
				changePIN(iIndex);
			}
			employeeMenu(iIndex);
			return;
		}

		cout << BRED << "\n" << string(NOTICE_SPACE, ' ') << "Tai khoan sai hoac khong ton tai - " << RESET;
		pauseScreen();
		iWrongTime++;
	}
}

/***********************************************************************
* Phan code cua admin
* @Description Hiển thị menu chức năng của admin và gọi chức năng được chọn
***********************************************************************/
void adminMenu() {
	while (true) {
		clearScreen();
		printHeader("MENU ADMIN");

		cout << BGREEN << string(INSIDE_MENU_SPACE, ' ') << "1. Them nhan vien" << RESET << endl;
		cout << BGREEN << string(INSIDE_MENU_SPACE, ' ') << "2. Xoa nhan vien" << RESET << endl;
		cout << BGREEN << string(INSIDE_MENU_SPACE, ' ') << "3. Tim nhan vien" << RESET << endl;
		cout << BGREEN << string(INSIDE_MENU_SPACE, ' ') << "4. Cap nhat thong tin" << RESET << endl;
		cout << BGREEN << string(INSIDE_MENU_SPACE, ' ') << "5. Hien thi thong tin nhan vien" << RESET << endl;
		cout << BRED   << string(INSIDE_MENU_SPACE, ' ') << "6. Thoat" << RESET << endl;

		cout << string(INSIDE_MENU_SPACE, ' ') << "Moi nhap: ";
		char cChoice = '7';
		cin >> cChoice;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		switch (cChoice) {
			case '1': {
				addEmployee();
				break;
			}
			case '2': {
				deleteEmployee();
				break;
			}
			case '3': {
				findEmployee();
				break;
			}
			case '4': {
				updateEmployee();
				break;
			}
			case '5': {
				printAllEmployees();
				break;
			}
			case '6': {
				return;
			}
			default: {
				break;
			}
		}
	}
}

/***********************************************************************
* 1 THEM NHAN VIEN
* @Description Thêm nhân viên mới vào danh sách và các file lưu trữ
* @attention Thoát sớm nếu tài khoản đã tồn tại hoặc số điện thoại, email không hợp lệ
* @attention PIN mặc định là 111111, nhân viên phải đổi khi đăng nhập
***********************************************************************/
void addEmployee() {
	cout << string(INSIDE_MENU_SPACE, ' ') << "Ten tai khoan: ";
	string strUserName;
	cin >> strUserName;

	if (findUserIndex(g_vecEmployees, strUserName) != -1) {
		cout << "\n" << string(NOTICE_SPACE, ' ') << "Tai khoan da ton tai ";
		pauseScreen();
		return;
	}

	string strPin = "111111";

	cout << string(INSIDE_MENU_SPACE, ' ') << "Ten: ";
	string strName;
	cin.ignore(1);
	getline(cin, strName);

	cout << string(INSIDE_MENU_SPACE, ' ') << "Dia chi nha: ";
	string strAddress;
	getline(cin, strAddress);

	cout << string(INSIDE_MENU_SPACE, ' ') << "So dien thoai: ";
	string strPhone;
	cin >> strPhone;

	cout << string(INSIDE_MENU_SPACE, ' ') << "Email: ";
	string strEmail;
	cin >> strEmail;

	User newEmployee(strName, strAddress, strPhone, strEmail, strUserName, strPin);
	if (newEmployee.getEmail() == INVALID_PHONE_EMAIL || newEmployee.getPhone() == INVALID_PHONE_EMAIL) {
		cout << string(NOTICE_SPACE, ' ') << "Email hoac so dien thoai khong dung quy chuan";
		pauseScreen();
		return;
	}

	saveProfile(newEmployee);


	ofstream fileEmployees("Employees.txt", ios::app);
	fileEmployees << strUserName << ' ' << strPin << endl;
	fileEmployees.close();

	cout << "\n" << string(NOTICE_SPACE, ' ') << "update file Employees.txt - ";
	pauseScreen();
	g_vecEmployees.push_back(newEmployee);
	clearScreen();
}

/***********************************************************************
* 2 XOA NHAN VIEN
* @Description Xóa nhân viên khỏi danh sách, xóa file hồ sơ và cập nhật Employees.txt
* @attention Thoát sớm nếu tài khoản không tồn tại
***********************************************************************/
void deleteEmployee() {
	cout << string(INSIDE_MENU_SPACE, ' ') << "Tai khoan: ";
	string strUserName;
	cin >> strUserName;

	int iIndex = findUserIndex(g_vecEmployees, strUserName);
	if (iIndex == -1) {
		cout << "\n" << string(NOTICE_SPACE, ' ') << "Tai khoan khong ton tai - ";
		pauseScreen();
		return;
	}

	remove((strUserName + ".txt").c_str());
	g_vecEmployees.erase(g_vecEmployees.begin() + iIndex);

	saveEmployees();

	cout << "\n" << string(NOTICE_SPACE, ' ') << "cap nhat lai thong tin cua file Employees.txt - ";
	pauseScreen();
}

/***********************************************************************
* 3 TIM VA IN RA THONG TIN NHAN VIEN
* @Description Tìm nhân viên theo tên đăng nhập và in thông tin cá nhân
* @attention Thoát sớm nếu tài khoản không tồn tại
***********************************************************************/
void findEmployee() {
	cout << string(INSIDE_MENU_SPACE, ' ') << "Tai khoan: ";
	string strUserName;
	cin >> strUserName;

	int iIndex = findUserIndex(g_vecEmployees, strUserName);
	if (iIndex == -1) {
		cout << "\n" << string(NOTICE_SPACE, ' ') << "Tai khoan khong ton tai - ";
		pauseScreen();
		return;
	}

	cout << endl;
	printBorder();
	printProfile(iIndex);
	cout << endl << string(INSIDE_MENU_SPACE, ' ');
	pauseScreen();
}

/***********************************************************************
* @Description Ghi thông tin cá nhân của nhân viên ra file <tên đăng nhập>.txt
* @attention Ghi đè nội dung cũ của file
* @attention Mỗi dòng gồm: họ tên, địa chỉ, số điện thoại, email
***********************************************************************/
void saveProfile(const User& employee) {
	ofstream fileProfile(employee.getUserName() + ".txt");
	fileProfile << employee.getName() << endl
				<< employee.getAddress() << endl
				<< employee.getPhone() << endl
				<< employee.getEmail() << endl;
	fileProfile.close();
}

/***********************************************************************
* @Description Ghi toàn bộ danh sách nhân viên (tên đăng nhập và PIN) ra file Employees.txt
* @attention Ghi đè nội dung cũ của file
* @attention Mỗi dòng có dạng: <tên đăng nhập> <PIN>
***********************************************************************/
void saveEmployees() {
	ofstream fileEmployees("Employees.txt");
	for (int i = 0; i < g_vecEmployees.size(); i++) {
		fileEmployees << g_vecEmployees[i].getUserName() << " " << g_vecEmployees[i].getPIN() << endl;
	}
	fileEmployees.close();
}

/***********************************************************************
* 4  CAP NHAT THONG TIN NHAN VIEN
* @Description Cập nhật họ tên, địa chỉ, số điện thoại hoặc email của nhân viên
* @attention Thoát sớm nếu tài khoản không tồn tại
* @attention Mỗi lần cập nhật thành công sẽ ghi lại file hồ sơ
***********************************************************************/
void updateEmployee() {
	cout << string(INSIDE_MENU_SPACE, ' ') << "Tai khoan: ";
	string strUserName;
	cin >> strUserName;

	int iIndex = findUserIndex(g_vecEmployees, strUserName);
	if (iIndex == -1) {
		cout << "\n" << string(NOTICE_SPACE, ' ') << "Tai khoan khong ton tai - ";
		pauseScreen();
		return;
	}

	char cChoice = '4';
	while (cChoice > '0' && cChoice < '5') {
		clearScreen();
		cout << string(BORDER_HEADER_SPACE, ' ') << string(15, '*') << "MENU UPDATE" << string(15, '*') << endl;
		cout << string(INSIDE_MENU_SPACE, ' ') << "1.Ho ten" << endl;
		cout << string(INSIDE_MENU_SPACE, ' ') << "2.Dia chi" << endl;
		cout << string(INSIDE_MENU_SPACE, ' ') << "3.So dien thoai" << endl;
		cout << string(INSIDE_MENU_SPACE, ' ') << "4.Email " << endl;
		cout << string(INSIDE_MENU_SPACE, ' ') << "5.Thoat" << endl;
		cout << string(BORDER_HEADER_SPACE, ' ') << string(40, '*') << endl;
		cout << string(INSIDE_MENU_SPACE, ' ') << "Lua chon: ";
		cin >> cChoice;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << endl;

		switch (cChoice) {
			case '1': {
				cout << string(INSIDE_MENU_SPACE, ' ') << "Ten moi: ";
				string strNewName;
				getline(cin, strNewName);
				g_vecEmployees[iIndex].setName(strNewName);
				cout << "\n" << string(NOTICE_SPACE, ' ') << "Thay doi thanh cong - Nhan Enter de tiep tuc";
				cin.get();
				saveProfile(g_vecEmployees[iIndex]);
				break;
			}
			case '2': {
				cout << string(INSIDE_MENU_SPACE, ' ') << "Dia chi moi: ";
				string strNewAddress;
				getline(cin, strNewAddress);
				g_vecEmployees[iIndex].setAddress(strNewAddress);
				cout << "\n" << string(NOTICE_SPACE, ' ') << "Thay doi thanh cong - Nhan Enter de tiep tuc";
				cin.get();
				saveProfile(g_vecEmployees[iIndex]);
				break;
			}
			case '3': {
				cout << string(INSIDE_MENU_SPACE, ' ') << "So dien thoai moi: ";
				string strNewPhone;
				cin >> strNewPhone;

				if (g_vecEmployees[iIndex].setPhone(strNewPhone)) {
					cout << string(NOTICE_SPACE, ' ') << "Thay doi thanh cong ";
					saveProfile(g_vecEmployees[iIndex]);
					pauseScreen();
				} else {
					cout << string(NOTICE_SPACE, ' ') << "So dien thoai khong hop le ";
					pauseScreen();
				}
				break;
			}
			case '4': {
				cout << string(INSIDE_MENU_SPACE, ' ') << "Email moi: ";
				string strNewEmail;
				cin >> strNewEmail;

				if (g_vecEmployees[iIndex].setEmail(strNewEmail)) {
					cout << string(NOTICE_SPACE, ' ') << "Thay doi thanh cong ";
					saveProfile(g_vecEmployees[iIndex]);
					pauseScreen();
				} else {
					cout << string(NOTICE_SPACE, ' ') << "Email khong hop le  ";
					pauseScreen();
				}
				break;
			}
			default: {
				break;
			}
		}
	}
}

/***********************************************************************
* 5 HIEN THI THONG TIN TOAN BO NHAN VIEN
* @Description In thông tin của tất cả nhân viên
***********************************************************************/
void printAllEmployees() {
	clearScreen();
	printBorder();

	for (int i = 0; i < g_vecEmployees.size(); i++) {
		printProfile(i);
		cout << endl;
		printBorder();
		cout << endl;
	}

	cout << "\n" << string(INSIDE_MENU_SPACE, ' ');
	pauseScreen();
}

/***********************************************************************
* Menu CHO NHAN VIEN
* @Description Hiển thị menu chức năng của nhân viên tại vị trí index và gọi chức năng được chọn
***********************************************************************/
void employeeMenu(const int index) {
	while (true) {
		clearScreen();
		cout << string(BORDER_HEADER_SPACE, ' ') << string(13, '*') << "MENU EMPLOYEE" << string(14, '*') << endl;
		cout << string(INSIDE_MENU_SPACE, ' ') << "1.Xem thong tin tai khoan" << endl;
		cout << string(INSIDE_MENU_SPACE, ' ') << "2.Doi PIN" << endl;
		cout << string(INSIDE_MENU_SPACE, ' ') << "3.Thoat" << endl;
		cout << string(BORDER_HEADER_SPACE, ' ') << string(40, '*') << endl;

		cout << string(INSIDE_MENU_SPACE, ' ') << "Moi nhap: ";
		char cChoice = '4';
		cin >> cChoice;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		switch (cChoice) {
			//Gọi hàm in thông tin cá nhân
			case '1': {
				cout << endl;
				printProfile(index);
				cout << "\n" << string(INSIDE_MENU_SPACE, ' ');
				pauseScreen();
				break;
			}
			case '2': {
				changePIN(index);
				break;
			}
			case '3': {
				return;
			}
			default: {
				break;
			}
		}
	}
}

/***********************************************************************
* 2. ĐỔI PIN
* @Description Đổi PIN cho nhân viên tại vị trí index
* @attention Phải nhập đúng PIN cũ và nhập lại PIN mới trùng khớp
* @attention Đổi thành công thì ghi lại toàn bộ Employees.txt
***********************************************************************/
void changePIN(const int index) {
	cout << endl << string(INSIDE_MENU_SPACE, ' ') << "Nhap ma PIN cu: ";
	string strOldPin = inputPassword();

	if (strOldPin != g_vecEmployees[index].getPIN()) {
		cout << string(NOTICE_SPACE, ' ') << "Da thay doi that bai - ";
		pauseScreen();
		return;
	}

	cout << endl << string(INSIDE_MENU_SPACE, ' ') << "Nhap ma PIN moi: ";
	string strNewPin = inputPassword();

	cout << endl << string(INSIDE_MENU_SPACE, ' ') << "Nhap lai ma PIN: ";
	string strConfirmPin = inputPassword();

	if (strNewPin == strConfirmPin) {
		cout << string(NOTICE_SPACE, ' ') << "Da thay doi thanh cong - ";

		g_vecEmployees[index].setPIN(strNewPin);
		saveEmployees();
	} else {
		cout << string(NOTICE_SPACE, ' ') << "Da thay doi that bai - ";
	}
	pauseScreen();
}

/***********************************************************************
* Load File thông tin người dùng
* @Description Đọc thông tin cá nhân từ file <tên đăng nhập>.txt
* @return Đối tượng Profile chứa thông tin đã đọc
* @attention Nếu file không mở được thì các trường là chuỗi rỗng, số điện thoại và email bị gán INVALID_PHONE_EMAIL
***********************************************************************/
Profile loadProfile(const string& userName) {
	ifstream fileProfile(userName + ".txt");

	string strName;
	string strAddress;
	string strPhone;
	string strEmail;

	getline(fileProfile, strName);
	getline(fileProfile, strAddress);
	getline(fileProfile, strPhone);
	getline(fileProfile, strEmail);

	fileProfile.close();
	return Profile(strName, strAddress, strPhone, strEmail);
}

/***********************************************************************
* Load file tên đăng nhập và PIN người dùng
* @Description Đọc danh sách tài khoản (tên đăng nhập và PIN) từ file, rồi nạp hồ sơ cá nhân cho từng người
* @return Danh sách User, rỗng nếu file không mở được
* @attention Mỗi dòng trong file có dạng: <tên đăng nhập> <PIN>
***********************************************************************/
vector<User> loadUsers(const string& fileName) {
	vector<User> vecUsers;
	ifstream fileUsers(fileName);

	string strUserName;
	string strPin;

	while (fileUsers >> strUserName >> strPin) {
		Profile profile = loadProfile(strUserName);
		vecUsers.push_back(User(profile.getName(), profile.getAddress(), profile.getPhone(), profile.getEmail(), strUserName, strPin));
	}
	fileUsers.close();
	return vecUsers;
}

/***********************************************************************
* @Description Tìm vị trí của tài khoản trong danh sách
* @return Vị trí trong vector, -1 nếu không tìm thấy
* @attention Quy ước == -1 không tồn tại, != -1 tồn tại
***********************************************************************/
template<typename T>
int findUserIndex(const vector<T>& users, const string& userName) {
	for (int i = 0; i < users.size(); i++) {
		if (users[i].getUserName() == userName) {
			return i;
		}
	}

	return -1;
}

/***********************************************************************
* @Description Kiểm tra tên đăng nhập và PIN có khớp trong danh sách
* @return true nếu tài khoản tồn tại và PIN đúng, ngược lại false
* @attention Chỉ trả về đúng/sai, không trả về vị trí tài khoản
***********************************************************************/
template<typename T>
bool checkLogin(const vector<T>& users, const string& userName, const string& pin) {
	int iIndex = findUserIndex(users, userName);

	return (iIndex != -1 && users[iIndex].getPIN() == pin);
}

/***********************************************************************
* @Description Nạp dữ liệu từ file rồi lặp menu chọn vai trò
***********************************************************************/
int main() {
	g_vecAdmin = loadUsers("Administrators.txt");
	g_vecEmployees = loadUsers("Employees.txt");

	while (true) {
		selectRole();
	}
}