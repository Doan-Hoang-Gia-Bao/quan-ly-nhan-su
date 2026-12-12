CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic
TARGET   = main.exe
OBJS     = main.o Application.o Console.o Profile.o User.o Validator.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

# Mỗi file .cpp biên dịch thành .o riêng
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Sửa file .h thì build lại tất cả cho chắc
$(OBJS): $(wildcard *.h)

clean:
ifeq ($(OS),Windows_NT)
	-del /Q /F *.o $(TARGET)
else
	rm -f *.o $(TARGET)
endif

.PHONY: all clean