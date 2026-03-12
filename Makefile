CC = g++
CFLAGS = -Wall -Wextra -std=c++11
SOURCES = vector.cpp main.cpp
OBJECTS = $(SOURCES:.cpp=.o)
EXECUTABLE = vector_app

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@

.cpp.o:
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(EXECUTABLE)