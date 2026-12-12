#ifndef USERMANAGER_H_INCLUDED_
#define USERMANAGER_H_INCLUDED_

#include <cstdio>
#include <fstream>
#include <string>
#include <vector>
#include "Constants.h"
#include "Profile.h"
#include "Validator.h"

/**********************************************************
* @Description Quản lý danh sách tài khoản kiểu T (T cần có
* getUserName(), getPassword(), setPassword() và hàm tạo
* T(name, address, phone, email, userName, password))
* và đồng bộ với file dữ liệu
**********************************************************/
template <typename T>
class UserManager {
public:
	explicit UserManager(const std::string& accountFile) {
		this->_strAccountFile = accountFile;
	}

	/**********************************************************
	* @Description Đọc file tài khoản và file hồ sơ [username].txt của từng người
	* @return false nếu không mở được file tài khoản
	* @attention Thiếu file hồ sơ thì hồ sơ của người đó để rỗng
	**********************************************************/
	bool load() {
		this->_vecUsers.clear();

		std::ifstream fileAccounts(this->_strAccountFile.c_str());
		if (!fileAccounts.is_open()) {
			return false;
		}

		std::string strUserName;
		std::string strPassword;
		while (fileAccounts >> strUserName >> strPassword) {
			Profile profile;
			this->readProfile(strUserName, profile);
			this->_vecUsers.push_back(T(profile.getName(), profile.getAddress(), profile.getPhone(),
				profile.getEmail(), strUserName, strPassword));
		}

		fileAccounts.close();
		return true;
	}

	/**********************************************************
	* @Description Ghi toàn bộ danh sách tài khoản ra file tài khoản
	* @return false nếu ghi file thất bại
	* @attention Mỗi dòng có dạng: <username> <password>
	**********************************************************/
	bool save() const {
		std::ofstream fileAccounts(this->_strAccountFile.c_str());
		if (!fileAccounts.is_open()) {
			return false;
		}

		for (size_t iIndex = 0; iIndex < this->_vecUsers.size(); iIndex++) {
			fileAccounts << this->_vecUsers[iIndex].getUserName() << ' ' << this->_vecUsers[iIndex].getPassword() << std::endl;
		}

		bool bResult = fileAccounts.good();
		fileAccounts.close();
		return bResult;
	}

	/**********************************************************
	* @Description Ghi hồ sơ của user ra file [username].txt
	* @return false nếu ghi file thất bại
	* @attention Mỗi thông tin một dòng: họ tên, địa chỉ, số điện thoại, email
	**********************************************************/
	bool saveProfile(const T& user) const {
		std::ofstream fileProfile((user.getUserName() + FILE_EXTENSION).c_str());
		if (!fileProfile.is_open()) {
			return false;
		}

		fileProfile << user.getName() << std::endl
			<< user.getAddress() << std::endl
			<< user.getPhone() << std::endl
			<< user.getEmail() << std::endl;

		bool bResult = fileProfile.good();
		fileProfile.close();
		return bResult;
	}

	/**********************************************************
	* @Description Đọc hồ sơ từ file [username].txt
	* @return false nếu không mở được file
	**********************************************************/
	bool readProfile(const std::string& userName, Profile& profile) const {
		std::ifstream fileProfile((userName + FILE_EXTENSION).c_str());
		if (!fileProfile.is_open()) {
			return false;
		}

		std::vector<std::string> vecLines(PROFILE_LINE_COUNT);
		for (size_t iLine = 0; iLine < vecLines.size(); iLine++) {
			std::getline(fileProfile, vecLines[iLine]);

			// Bỏ ký tự \r nếu file được tạo trên hệ điều hành khác
			if (!vecLines[iLine].empty() && vecLines[iLine].back() == '\r') {
				vecLines[iLine].pop_back();
			}
		}

		fileProfile.close();
		profile = Profile(vecLines[0], vecLines[1], vecLines[2], vecLines[3]);
		return true;
	}

	/**********************************************************
	* @Description Thêm user: tạo file hồ sơ rồi cập nhật file tài khoản
	* @return false nếu ghi file thất bại (danh sách và file được hoàn tác)
	**********************************************************/
	bool add(const T& user) {
		if (!this->saveProfile(user)) {
			return false;
		}

		this->_vecUsers.push_back(user);
		if (!this->save()) {
			this->_vecUsers.pop_back();
			std::remove((user.getUserName() + FILE_EXTENSION).c_str());
			return false;
		}

		return true;
	}

	/**********************************************************
	* @Description Xóa user: cập nhật file tài khoản rồi xóa file hồ sơ
	* @return false nếu ghi file thất bại (danh sách được hoàn tác)
	**********************************************************/
	bool remove(const int index) {
		T backup = this->_vecUsers[static_cast<size_t>(index)];

		this->_vecUsers.erase(this->_vecUsers.begin() + index);
		if (!this->save()) {
			this->_vecUsers.insert(this->_vecUsers.begin() + index, backup);
			return false;
		}

		std::remove((backup.getUserName() + FILE_EXTENSION).c_str());
		return true;
	}

	/**********************************************************
	* @Description Đổi password của user và ghi file tài khoản
	* @return false nếu password không hợp lệ hoặc ghi file thất bại
	* (password cũ được giữ lại)
	**********************************************************/
	bool updatePassword(const int index, const std::string& newPassword) {
		T& user = this->_vecUsers[static_cast<size_t>(index)];
		std::string strOldPassword = user.getPassword();

		if (!user.setPassword(newPassword)) {
			return false;
		}

		if (!this->save()) {
			user.setPassword(strOldPassword);
			return false;
		}

		return true;
	}

	/**********************************************************
	* @Description Tìm vị trí của username (phân biệt hoa thường)
	* @return Vị trí trong danh sách, -1 nếu không tìm thấy
	**********************************************************/
	int findIndex(const std::string& userName) const {
		for (size_t iIndex = 0; iIndex < this->_vecUsers.size(); iIndex++) {
			if (this->_vecUsers[iIndex].getUserName() == userName) {
				return static_cast<int>(iIndex);
			}
		}

		return -1;
	}

	/**********************************************************
	* @Description Kiểm tra username đã tồn tại (không phân biệt hoa thường)
	* @attention Vì tên file [username].txt không phân biệt hoa thường trên Windows
	**********************************************************/
	bool exists(const std::string& userName) const {
		std::string strLowerName = Validator::toLowerCase(userName);

		for (size_t iIndex = 0; iIndex < this->_vecUsers.size(); iIndex++) {
			if (Validator::toLowerCase(this->_vecUsers[iIndex].getUserName()) == strLowerName) {
				return true;
			}
		}

		return false;
	}

	/**********************************************************
	* @Description Kiểm tra đăng nhập
	* @return Vị trí của tài khoản nếu đúng username và password, ngược lại -1
	**********************************************************/
	int findLoginIndex(const std::string& userName, const std::string& password) const {
		int iIndex = this->findIndex(userName);

		if (iIndex >= 0 && this->_vecUsers[static_cast<size_t>(iIndex)].getPassword() == password) {
			return iIndex;
		}

		return -1;
	}

	size_t getCount() const {
		return this->_vecUsers.size();
	}

	T& getUser(const int index) {
		return this->_vecUsers[static_cast<size_t>(index)];
	}

	const T& getUser(const int index) const {
		return this->_vecUsers[static_cast<size_t>(index)];
	}

private:
	std::string _strAccountFile;
	std::vector<T> _vecUsers;
};

#endif
