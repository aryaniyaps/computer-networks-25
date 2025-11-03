# TCP File Transfer

A simple TCP-based file transfer system with server and client programs.

## Build

```bash
make
```

## Usage

1. Start the server:
```bash
./server
```

2. Send a file from client:
```bash
./client <server_ip> <filename>
```

Example:
```bash
./client 127.0.0.1 test.txt
```

## Features

- Binary file transfer support
- Simple TCP socket implementation
- Server stores received files locally with original filename