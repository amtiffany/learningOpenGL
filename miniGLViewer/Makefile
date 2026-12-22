CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O0 -g
LDLIBS = -lGLEW -lglut -lGL

SOURCES = drawSingleObj.cpp parseSimpleObj.cpp cylinder.cpp
TARGET = viewer

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LDLIBS)

single: 
	$(CXX) drawSingleObj.cpp parseSimpleObj.cpp $(LDLIBS) -o single

multiple: 
	$(CXX) drawMultipleObjs.cpp parseSimpleObj.cpp cylinder.cpp cone.cpp $(LDLIBS) -o multiple

.PHONY: clean
clean:
	rm -f $(TARGET)
	rm single
	rm multiple
