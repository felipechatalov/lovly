CC = gcc
CFLAGS = -Wall -g 
LDFLAGS = 
TARGET = lovly

# Source files with their paths
SOURCES = lovly.c lexer/lexer.c parser/parser.c

# Convert .c files to .o files (keep same name)
OBJECTS = $(SOURCES:.c=.o)

# Default target
all: $(TARGET)

# Link object files to create the executable
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

# Pattern rule for compiling .c files to .o files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Run the program
run: $(TARGET)
	./$(TARGET)

# Clean up
clean:
	rm -f $(TARGET) $(OBJECTS)

.PHONY: all clean run
