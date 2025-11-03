# Factorial Server - TCP Socket Programming

A simple TCP client-server application where the client sends a number to the server, and the server responds with the factorial of that number.

## Files
- `server.c` - TCP server that calculates factorial
- `client.c` - TCP client that sends numbers and receives factorial results
- `Makefile` - Build configuration

## Build
```bash
make all
```

## Usage

### Start the server
```bash
make run-server
# or
./server
```

### Run the client
```bash
make run-client
# or
./client [server_ip]
```

The server listens on port 8080. The client will prompt you to enter a number, then display the factorial result received from the server.

## Example
```
Server output:
Factorial server listening on port 8080
Received number: 5
Sent factorial: 120

Client output:
Enter a number to calculate factorial: 5
Number sent: 5
Factorial of 5 is: 120
```