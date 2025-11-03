# UDP File Transfer

A simple file transfer implementation using UDP sockets in C with reliability mechanisms.

## Features

- **Binary file transfer** over UDP
- **Packet sequencing** to ensure correct ordering
- **Acknowledgment mechanism** (ACK/NACK)
- **Timeout and retransmission** for lost packets
- **Reliable delivery** despite UDP's unreliable nature

## How It Works

### Protocol Design

1. **Filename Transfer**: Client first sends the filename to the server and waits for acknowledgment
2. **File Packets**: File is split into packets with:
   - Sequence number
   - Total packet count
   - Data length
   - Binary data (up to 1024 bytes)
3. **ACK/NACK System**: 
   - Server sends ACK for correctly received packets
   - Server sends NACK for out-of-order packets
4. **Retransmission**: Client retries up to 5 times if ACK is not received within timeout

### Packet Structure

```c
typedef struct {
    unsigned int seq_num;        // Sequence number
    unsigned int total_packets;  // Total number of packets
    unsigned int data_len;       // Length of data in this packet
    char data[1024];             // File data
} FilePacket;
```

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

The server will listen on port 8080 and wait for incoming file transfers.

### Send a File from Client

```bash
./client <server_ip> <filename>
```

Example:
```bash
./client 127.0.0.1 test.jpg
```

## Example Session

**Terminal 1 (Server):**
```
$ ./server
UDP File Transfer Server listening on port 8080
Receiving file: test.txt from 127.0.0.1:54321
Received packet 0 of 3 (expected: 0, size: 1024 bytes)
Received packet 1 of 3 (expected: 1, size: 1024 bytes)
Received packet 2 of 3 (expected: 2, size: 512 bytes)
File transfer complete: 3 packets received
File 'test.txt' saved successfully
```

**Terminal 2 (Client):**
```
$ ./client 127.0.0.1 test.txt
File size: 2560 bytes, Total packets: 3
Sending file: test.txt to 127.0.0.1:8080
Filename acknowledged by server
Sent packet 1/3 (1024 bytes)
Packet 0 acknowledged
Sent packet 2/3 (1024 bytes)
Packet 1 acknowledged
Sent packet 3/3 (512 bytes)
Packet 2 acknowledged

File transfer complete! Sent 3 packets
```

## Configuration

You can modify these constants in the source code:

- `PORT`: Server port (default: 8080)
- `BUFFER_SIZE`: Maximum data per packet (default: 1024 bytes)
- `TIMEOUT_SEC`: ACK timeout in seconds (default: 2)
- `MAX_RETRIES`: Maximum retransmission attempts (default: 5)

## Reliability Features

1. **Sequence Numbers**: Each packet has a sequence number to detect out-of-order delivery
2. **Acknowledgments**: Server acknowledges each received packet
3. **Timeouts**: Client waits for ACK with timeout
4. **Retransmission**: Lost packets are automatically retransmitted
5. **Total Packet Count**: Server knows when transfer is complete

## Limitations

- Single-threaded server (handles one transfer at a time)
- No flow control or congestion control
- Fixed packet size
- No encryption or authentication

## Clean Up

```bash
make clean
```

This removes the compiled executables.
