# Daytime Server - UDP Implementation

A simple implementation of a daytime server and client using UDP (User Datagram Protocol) in C.

## Overview

This implementation demonstrates UDP socket programming in C. Unlike the TCP version, UDP is:
- **Connectionless**: No connection establishment (no handshake)
- **Unreliable**: No guarantee of delivery or order
- **Faster**: Lower overhead due to no connection management
- **Message-oriented**: Preserves message boundaries

## Files

- `server.c` - UDP daytime server implementation
- `client.c` - UDP daytime client implementation
- `Makefile` - Build configuration

## Building

Compile both server and client:
```bash
make
```

Or compile individually:
```bash
make server
make client
```

## Usage

### Running the Server

Start the server (listens on port 13):
```bash
./server
```

The server will wait for UDP datagrams and respond with the current date/time.

### Running the Client

Connect to the server:
```bash
./client <server_ip>
```

Example:
```bash
./client 127.0.0.1
```

## Key Differences from TCP

### Server
- Uses `SOCK_DGRAM` instead of `SOCK_STREAM`
- No `listen()` or `accept()` calls
- Uses `recvfrom()` to receive data with client address
- Uses `sendto()` to send data to specific client

### Client
- Uses `SOCK_DGRAM` instead of `SOCK_STREAM`
- No `connect()` call needed
- Uses `sendto()` to send data to server
- Uses `recvfrom()` to receive response
- Includes timeout handling for reliability

## Protocol

1. Client sends "GET_DAYTIME" message to server
2. Server receives the message and client address
3. Server responds with current date/time
4. Client receives and displays the response

## Cleanup

Remove compiled binaries:
```bash
make clean
```

## Notes

- Default port: 13 (standard daytime protocol port)
- Client has a 5-second timeout for responses
- Server runs indefinitely until terminated (Ctrl+C)
- UDP doesn't guarantee message delivery - packets may be lost
- Each request is independent (stateless)

## Advantages of UDP

- Lower latency
- No connection overhead
- Suitable for simple request-response patterns
- Better for applications that can tolerate packet loss

## Disadvantages of UDP

- No delivery guarantee
- No automatic retransmission
- No congestion control
- Application must handle reliability if needed
