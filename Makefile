CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

TARGET = lab7
SRC = lab7.cpp
HDR = lab7.h

$(TARGET): $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
