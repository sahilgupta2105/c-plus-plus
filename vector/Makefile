SDK_PATH = $(shell xcrun --show-sdk-path)

CC = /opt/homebrew/opt/llvm/bin/clang++
CFLAGS = -Wall -Wextra -std=c++17 -fsanitize=address -isysroot $(SDK_PATH) -MMD -MP -O2
SOURCES = main.cpp
OBJECTS = $(SOURCES:.cpp=.o)
EXECUTABLE = vector_app

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $@

.cpp.o:
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(EXECUTABLE)

-include $(SOURCES:.cpp=.d)