CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -Isrc
LDFLAGS  := -lraylib -lm -ldl -lpthread

TARGET   := game
SRCDIR   := src
SRCS     := $(SRCDIR)/main.cpp $(SRCDIR)/model_manager.cpp
OBJS     := $(SRCS:.cpp=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(SRCDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(OBJS)
