CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

TARGET = password_creator
SRC = password_creator.cpp generator.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
