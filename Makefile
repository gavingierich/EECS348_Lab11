
CXX = g++
CXXFLAGS = -c -Wall -std=c++17

TARGET = lab11

all: $(TARGET)

$(TARGET): 348_Lab11.o
	$(CXX) 348_Lab11.o -o $(TARGET)

348_Lab11.o: 348_Lab11.cpp
	$(CXX) $(CXXFLAGS) 348_Lab11.cpp -o 348_Lab11.o

clean:
	rm -f *.o $(TARGET)