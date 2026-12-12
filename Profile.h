#ifndef PROFILE_H_INCLUDED_
#define PROFILE_H_INCLUDED_

#include <string>

class Profile {
public:
	Profile();
	Profile(const std::string& name, const std::string& address, const std::string& phone, const std::string& email);

	std::string getName() const;
	std::string getAddress() const;
	std::string getPhone() const;
	std::string getEmail() const;

	bool setName(const std::string& name);
	bool setAddress(const std::string& address);
	bool setPhone(const std::string& phone);
	bool setEmail(const std::string& email);

private:
	std::string _strName;
	std::string _strAddress;
	std::string _strPhone;
	std::string _strEmail;
};

#endif
