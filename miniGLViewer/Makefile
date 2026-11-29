CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O0 -g
LDLIBS = -lGLEW -lglut -lGL

SOURCES = main.cpp parseSimpleObj.cpp
TARGET = viewer

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDLIBS)

multiple: 
	$(CXX) drawMultipleObjs.cpp parseSimpleObj.cpp $(LDLIBS) -o multiple

.PHONY: clean
clean:
	rm -f $(TARGET)
	rm multiple