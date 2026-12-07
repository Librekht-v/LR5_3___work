# сборка проекта для лабораторной работы 5 (вариант 13)
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic

TARGET = kingdom
SRCS = main.cpp Person.cpp ThroneInheritance.cpp Command.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# запуск программы в обычном режиме
run: $(TARGET)
	./$(TARGET)

# запуск встроенных тестов
test: $(TARGET)
	./$(TARGET) --test

clean:
	rm -f $(OBJS) $(TARGET)
