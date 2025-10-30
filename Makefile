
CXX = g++
CXXFLAGS = -Wall -std=c++17
TARGET = lab_9

all: $(TARGET)

$(TARGET): lab_9.cpp
	$(CXX) $(CXXFLAGS) lab_9.cpp -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

