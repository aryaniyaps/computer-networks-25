# Daytime Server TCP

A simple implementation of the Daytime Protocol (RFC 867) using TCP sockets in C.

## Description

The Daytime Protocol is a simple network protocol that returns the current date and time as a human-readable string. This implementation includes:
- **Server**: Listens on port 13 and sends the current date/time to any connecting client
- **Client**: Connects to the server and receives the daytime information

## Features

- TCP socket programming in C
- Server handles multiple clients sequentially
- Proper error handling
- Clean connection management
- Socket option SO_REUSEADDR for quick restart

## Building

### Build both server and client:
```bash
make
```

### Build individually:
```bash
make server
make client
```

### Clean build artifacts:
```bash
make clean
```

## Usage

### Running the Server

Open a terminal and run:
```bash
make run-server
```

Or directly:
```bash
./server
```

The server will start listening on port 13. Note: Port 13 is a privileged port (< 1024), so you may need to run with sudo:
```bash
sudo ./server
```

### Running the Client

Open another terminal and run:
```bash
make run-client
```

Or directly with a specific server IP:
```bash
./client 127.0.0.1
```

You can also use the Makefile with SERVER_IP parameter:
```bash
make run-client SERVER_IP=192.168.1.100
```

## Example Output

### Server:
```
Daytime server listening on port 13...
Client connected from 127.0.0.1:54321
Sent daytime: Sat Nov  2 10:30:45 2025
```

### Client:
```
Connecting to server 127.0.0.1:13...
Connected to server!

Received daytime from server:
Sat Nov  2 10:30:45 2025

Connection closed.
```

## Protocol Details

- **Port**: 13 (standard daytime port)
- **Protocol**: TCP
- **Format**: ASCII text string with current date and time
- The server sends the time and immediately closes the connection

## Notes

- Port 13 requires root privileges on most Unix-like systems
- If you want to use a non-privileged port (>1024), modify the PORT constant in both files
- The server runs indefinitely until terminated with Ctrl+C

## Testing with netcat

You can also test the server using netcat:
```bash
nc localhost 13
```
