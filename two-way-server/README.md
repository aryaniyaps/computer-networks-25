# Two-Way TCP Socket Communication in C

This project demonstrates two-way communication between a client and server using TCP sockets in C.

## Files

- `server.c` - TCP server implementation
- `client.c` - TCP client implementation
- `Makefile` - Build configuration

## Features

- Two-way communication between client and server
- TCP socket programming
- Error handling
- Graceful connection termination
- Port reusability

## Building

Compile both programs using make:

```bash
make
```

Or compile individually:

```bash
gcc -Wall -Wextra -std=c99 -o server server.c
gcc -Wall -Wextra -std=c99 -o client client.c
```

## Running

### Start the Server

In one terminal:

```bash
./server
```

The server will start listening on port 8080.

### Start the Client

In another terminal:

```bash
./client
```

The client will connect to the server at 127.0.0.1:8080.

## Usage

Once connected:
1. The client sends a message first
2. The server receives and displays the message
3. The server sends a response
4. The client receives and displays the response
5. The cycle repeats

Type `exit` from either side to close the connection.

## Example Session

**Terminal 1 (Server):**
```
Server socket created successfully
Socket bound to port 8080
Server listening on port 8080...
Client connected: 127.0.0.1:xxxxx
Client: Hello from client!
Server: Hello from server!
```

**Terminal 2 (Client):**
```
Client socket created successfully
Connected to server at 127.0.0.1:8080
Type 'exit' to quit

Client: Hello from client!
Server: Hello from server!
```

## Cleanup

Remove compiled binaries:

```bash
make clean
```

## Technical Details

- **Protocol**: TCP (SOCK_STREAM)
- **Port**: 8080
- **Buffer Size**: 1024 bytes
- **Address**: IPv4 (AF_INET)
- **Server Address**: INADDR_ANY (all interfaces)
- **Client Address**: 127.0.0.1 (localhost)
