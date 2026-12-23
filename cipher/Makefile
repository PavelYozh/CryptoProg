CXX = g++
CXXFLAGS = -std=c++11 -Wall
LDFLAGS = -lcryptopp

TARGET = cipher
SRC = cipher.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)

clean:
	rm -f $(TARGET)
