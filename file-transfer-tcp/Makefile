# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c11

# Target executables
SERVER = server
CLIENT = client

# Source files
SERVER_SRC = server.c
CLIENT_SRC = client.c

# Default target
all: $(SERVER) $(CLIENT)

# Build server
$(SERVER): $(SERVER_SRC)
	$(CC) $(CFLAGS) -o $(SERVER) $(SERVER_SRC)

# Build client
$(CLIENT): $(CLIENT_SRC)
	$(CC) $(CFLAGS) -o $(CLIENT) $(CLIENT_SRC)

# Clean build artifacts
clean:
	rm -f $(SERVER) $(CLIENT)

# Rebuild everything
rebuild: clean all

# Run server
run-server: $(SERVER)
	./$(SERVER)

# Run client (usage: make run-client SERVER_IP=127.0.0.1 FILE=test.txt)
run-client: $(CLIENT)
	./$(CLIENT) $(or $(SERVER_IP),127.0.0.1) $(FILE)

.PHONY: all clean rebuild run-server run-client