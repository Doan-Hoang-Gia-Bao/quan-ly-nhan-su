#ifndef APPLICATION_H_INCLUDED_
#define APPLICATION_H_INCLUDED_

#include <string>
#include "Profile.h"
#include "User.h"
#include "UserManager.h"

enum ChangeResult {
	CHANGE_SUCCESS,
	CHANGE_CANCELLED,
	CHANGE_FILE_ERROR
};

enum ProfileField {
	FIELD_NAME,
	FIELD_ADDRESS,
	FIELD_PHONE,
	FIELD_EMAIL
};

class Application {
public:
	Application();

	void run();

private:
	// Đăng nhập
	bool login();
	bool forceChangeDefaultPassword(const int index);

	// Chức năng admin
	void adminMenu();
	void addEmployee();
	void deleteEmployee();
	void findEmployee();
	void updateEmployee();
	void updateField(const int index, const ProfileField field);
	void printAllEmployees() const;

	// Chức năng employee
	void employeeMenu(const int index);
	void viewAccount(const int index) const;
	ChangeResult changePassword(const int index, const bool forced);

	// Hàm bổ trợ
	bool inputUserName(std::string& userName) const;
	static bool inputField(const std::string& label, bool (*pValidator)(const std::string&),
		const std::string& errorMessage, std::string& value);
	static void printProfile(const Profile& profile);

	UserManager<User> _admins;
	UserManager<User> _employees;
};

#endif
