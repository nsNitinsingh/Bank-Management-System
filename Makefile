CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
SOURCES = src/main.cpp src/Account.cpp src/Transaction.cpp src/Bank.cpp
TARGET = bank

all:
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe
