CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2

UNAME_S := $(shell uname -s)

ifeq ($(UNAME_S),Darwin)
  LDLIBS := -framework OpenGL -framework GLUT
else
  LDLIBS := -lglut -lGL -lGLU
endif

TARGET := rocket
SRC := rocket.cpp

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDLIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
