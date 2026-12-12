#pragma once

#include <string>
#include "Console.h"
#include "Profile.h"
#include "User.h"
#include "UserManager.h"
#include "Validator.h"

class Application {
public:
	Application();

	void run();

private:
	// Đăng nhập
	bool loginAdmin();
	bool loginEmployee();
	void forceChangeDefaultPassword(const int index);

	// Chức năng admin
	void adminMenu();
	void addEmployee();
	void deleteEmployee();
	void findEmployee();
	void updateEmployee();
	void saveProfileChange(const User& employee) const;
	void printAllEmployees() const;

	// Chức năng employee
	void employeeMenu(const int index);
	void viewAccount(const int index) const;
	void changePassword(const int index);

	// Hàm bổ trợ
	bool inputUserName(std::string& userName) const;
	bool inputText(const std::string& label, std::string& value) const;
	bool inputPhone(const std::string& label, std::string& value) const;
	bool inputEmail(const std::string& label, std::string& value) const;
	void printProfile(const Profile& profile) const;

	Console _console;
	Validator _validator;
	UserManager<User> _admins;
	UserManager<User> _employees;
};
