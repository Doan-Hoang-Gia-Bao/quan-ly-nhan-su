#ifndef USER_H_INCLUDED_
#define USER_H_INCLUDED_

#include <string>
#include "Profile.h"

class User : public Profile {
public:
	User(const std::string& name, const std::string& address, const std::string& phone, const std::string& email,
		const std::string& userName, const std::string& password);

	std::string getUserName() const;
	std::string getPassword() const;
	bool setPassword(const std::string& password);

private:
	std::string _strUserName;
	std::string _strPassword;
};

#endif
