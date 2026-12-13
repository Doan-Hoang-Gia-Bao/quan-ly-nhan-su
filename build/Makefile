CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic
SRC_DIR  = ../src
TARGET   = main.exe
OBJS     = main.o Application.o Console.o Profile.o User.o Validator.o

# Tìm file .cpp và .h trong thư mục src
vpath %.cpp $(SRC_DIR)
vpath %.h $(SRC_DIR)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

# Mỗi file .cpp biên dịch thành .o riêng (đặt ngay trong thư mục build)
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Sửa file .h thì build lại tất cả cho chắc
$(OBJS): $(wildcard $(SRC_DIR)/*.h)

clean:
	-del /Q /F *.o $(TARGET)

.PHONY: all clean
