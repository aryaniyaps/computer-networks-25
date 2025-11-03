# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c11

# Target executables
SENDER = sender
RECEIVER = receiver

# Source files
SENDER_SRC = sender.c
RECEIVER_SRC = receiver.c

# Default target
all: $(SENDER) $(RECEIVER)

# Build sender
$(SENDER): $(SENDER_SRC)
	$(CC) $(CFLAGS) -o $(SENDER) $(SENDER_SRC)

# Build receiver
$(RECEIVER): $(RECEIVER_SRC)
	$(CC) $(CFLAGS) -o $(RECEIVER) $(RECEIVER_SRC)

# Clean build artifacts
clean:
	rm -f $(SENDER) $(RECEIVER)

# Rebuild everything
rebuild: clean all

# Run receiver
run-receiver: $(RECEIVER)
	./$(RECEIVER)

# Run sender (usage: make run-sender SERVER_IP=127.0.0.1)
run-sender: $(SENDER)
	./$(SENDER) $(or $(SERVER_IP),127.0.0.1)

.PHONY: all clean rebuild run-receiver run-sender
