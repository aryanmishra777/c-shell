# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall -g

# Source files
SRCS = main.c shell.c hop.c log.c proclore.c reveal.c seek.c system_commands.c activities.c ping.c fg_bg.c neonate.c iman.c

# Object files
OBJS = $(SRCS:.c=.o)

# Executable
TARGET = shell

# Default target
all: $(TARGET)

# Link object files to create the executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Compile .c files to .o files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up object files and the executable
clean:
	rm -f $(OBJS) $(TARGET)

# Run the shell program
run: $(TARGET)
	./$(TARGET)

# Phony targets (targets that aren't actual files)
.PHONY: all clean run
