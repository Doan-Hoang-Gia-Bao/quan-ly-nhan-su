#ifndef CONSTANTS_H_INCLUDED_
#define CONSTANTS_H_INCLUDED_

#include <cstddef>

// ===== Màu sắc (mã ANSI escape) =====
const char* const COLOR_RESET  = "\033[0m";
const char* const COLOR_RED    = "\033[91m";
const char* const COLOR_GREEN  = "\033[92m";
const char* const COLOR_YELLOW = "\033[93m";
const char* const COLOR_BLUE   = "\033[94m";
const char* const COLOR_CYAN   = "\033[96m";

// ===== Tên file dữ liệu =====
const char* const ADMIN_FILE     = "Administrators.txt";
const char* const EMPLOYEE_FILE  = "Employees.txt";
const char* const FILE_EXTENSION = ".txt";

// ===== Hằng số hệ thống =====
const char* const DEFAULT_PASSWORD = "111111";
const int MAX_WRONG_TIME = 3;
const int DELAY_TIME = 1000;

// ===== Ràng buộc dữ liệu =====
const size_t PHONE_LENGTH = 10;
const size_t MIN_PASSWORD_LENGTH = 6;
const size_t MAX_PASSWORD_LENGTH = 32;
const size_t MAX_USERNAME_LENGTH = 30;
const size_t MAX_TEXT_LENGTH = 100;
const size_t MAX_EMAIL_LENGTH = 100;
const size_t MIN_TOP_LEVEL_DOMAIN_LENGTH = 2;
const size_t PROFILE_LINE_COUNT = 4;   // họ tên, địa chỉ, số điện thoại, email

// ===== Căn lề giao diện =====
const int INSIDE_MENU_SPACE = 37;      // các option + thao tác trong menu
const int HEADER_SPACE = 42;           // tiêu đề
const int BORDER_HEADER_SPACE = 34;    // viền ==
const int NOTICE_SPACE = 30;           // thông báo sau mỗi thao tác
const int HEADER_BORDER_WIDTH = 32;    // độ dài viền ==
const int MENU_BORDER_WIDTH = 24;      // độ dài viền *

#endif
