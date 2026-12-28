# Makefile for SmartDesk IT Support Management System

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -I.
LDFLAGS = -lm

# Source files
SRCS = main.c \
       auth.c \
       users.c \
       tickets.c \
       technicians.c \
       equipment.c \
       queue.c \
       priority_queue.c \
       stack.c \
       notifications.c \
       statistics.c \
       file_manager.c \
       validation.c \
       utils.c

# Object files
OBJS = $(SRCS:.c=.o)

# Target executable
TARGET = smartdesk

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Build debug target
debug: CFLAGS += -DDEBUG
debug: $(TARGET)

# Clean build artifacts
clean:
	rm -f $(OBJS) $(TARGET)

# Run the application
run: $(TARGET)
	./$(TARGET)

# Show help
help:
	@echo "Makefile for SmartDesk project"
	@echo " "
	@echo "Targets:"
	@echo "  all      - Build the application"
	@echo "  clean    - Remove object files and executable"
	@echo "  run      - Build and run the application"
	@echo "  debug    - Build with debug symbols"
	@echo "  help     - Show this help message"

.PHONY: all clean run debug help