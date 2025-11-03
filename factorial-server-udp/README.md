# UDP Factorial Server

A simple client-server application using UDP sockets in C that calculates factorial of a number.

## Features

- **UDP communication** - Fast, connectionless protocol
- **Factorial calculation** - Server computes factorial and returns result
- **Error handling** - Handles negative numbers and overflow prevention
- **Timeout mechanism** - Client waits with timeout for server response

## How It Works

1. Client sends a number to the server via UDP
2. Server receives the number and calculates its factorial
3. Server sends the result back to the client
4. Client displays the result

## Building

```bash
make
```

This will compile both `server` and `client` executables.

## Usage

### Start the Server

```bash
./server
```

The server will listen on port 8080 and wait for client requests.

### Send Request from Client

```bash
./client <server_ip> <number>
```

Example:
```bash
./client 127.0.0.1 5
```

## Example Session

**Terminal 1 (Server):**
```
$ ./server
UDP Factorial Server listening on port 8080
Waiting for client requests...

Received request from 127.0.0.1:54321
Number received: 5
Factorial of 5 = 120
Response sent

Received request from 127.0.0.1:54322
Number received: 10
Factorial of 10 = 3628800
Response sent
```

**Terminal 2 (Client):**
```
$ ./client 127.0.0.1 5
Sending request to server 127.0.0.1:8080
Number to calculate factorial: 5
Request sent, waiting for response...

Factorial of 5 = 120
```

```
$ ./client 127.0.0.1 10
Sending request to server 127.0.0.1:8080
Number to calculate factorial: 10
Request sent, waiting for response...

Factorial of 10 = 3628800
```

## Configuration

- `PORT`: Server port (default: 8080)
- `TIMEOUT_SEC`: Client timeout in seconds (default: 5)
- Maximum number: 20 (to prevent overflow)

## Error Handling

The server handles the following error cases:

1. **Negative numbers**: Returns error message
2. **Numbers > 20**: Returns error message to prevent overflow
3. **Invalid input**: Handled gracefully

### Error Examples

```bash
$ ./client 127.0.0.1 -5
Sending request to server 127.0.0.1:8080
Number to calculate factorial: -5
Request sent, waiting for response...

ERROR: Factorial is not defined for negative numbers
```

```bash
$ ./client 127.0.0.1 25
Sending request to server 127.0.0.1:8080
Number to calculate factorial: 25
Request sent, waiting for response...

ERROR: Number too large (max 20 to prevent overflow)
```

## Factorial Values Reference

| n  | Factorial(n) |
|----|--------------|
| 0  | 1            |
| 1  | 1            |
| 5  | 120          |
| 10 | 3,628,800    |
| 15 | 1,307,674,368,000 |
| 20 | 2,432,902,008,176,640,000 |

## Clean Up

```bash
make clean
```

This removes the compiled executables.

## Notes

- UDP is connectionless, so there's no persistent connection
- The server can handle multiple clients (one request at a time)
- No acknowledgment of packet delivery (inherent UDP limitation)
- Client timeout prevents indefinite waiting
