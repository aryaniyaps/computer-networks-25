# Go-Back-N (GBN) Protocol Simulation using TCP

This project implements a **Go-Back-N (GBN)** Automatic Repeat Request (ARQ) protocol simulation using TCP sockets. The GBN protocol is a sliding window protocol that allows the sender to transmit multiple packets before receiving acknowledgments, improving efficiency over stop-and-wait protocols.

## Overview

### Go-Back-N Protocol Features

- **Sliding Window**: The sender can have up to N unacknowledged packets in transit
- **Cumulative ACK**: Receiver sends ACK for the last correctly received in-order packet
- **Timeout and Retransmission**: On timeout, sender retransmits all packets from the base of the window
- **Sequence Numbers**: Uses modulo arithmetic for sequence numbering (0-7)
- **Window Size**: Configured to 4 packets

### Implementation Details

- **Window Size**: 4 packets
- **Sequence Number Range**: 0-7 (MAX_SEQ = 8)
- **Timeout**: 2 seconds
- **Packet Loss Simulation**: Random packet/ACK loss for realistic testing
- **Total Packets**: Sends 20 test packets

## Files

- `sender.c` - GBN sender implementation
- `receiver.c` - GBN receiver implementation
- `Makefile` - Build automation
- `README.md` - This file

## Protocol Behavior

### Sender
1. Maintains a sliding window of size 4
2. Sends packets within the window
3. Waits for ACKs with timeout
4. On timeout: Goes back and retransmits all unacknowledged packets
5. On ACK: Slides window forward

### Receiver
1. Accepts only in-order packets
2. Discards out-of-order packets
3. Sends ACK for each correctly received in-order packet
4. Sends duplicate ACK for out-of-order packets (ACK for last in-order packet)
5. Simulates packet corruption/loss randomly

## Building

```bash
# Build both sender and receiver
make

# Build only sender
make sender

# Build only receiver
make receiver

# Clean build artifacts
make clean

# Rebuild from scratch
make rebuild
```

## Running

### Terminal 1 - Start Receiver
```bash
# Run receiver
make run-receiver

# Or directly
./receiver
```

### Terminal 2 - Start Sender
```bash
# Run sender (connects to localhost)
make run-sender

# Connect to a different IP
make run-sender SERVER_IP=192.168.1.100

# Or directly
./sender
./sender 192.168.1.100
```

## Example Output

### Receiver Output
```
[RECEIVER] Listening on port 8080...
[RECEIVER] Sender connected!
[RECEIVER] Starting Go-Back-N reception...

[RECEIVER] Received packet with sequence number: 0 (Expected: 0)
[RECEIVER] Packet is in order. Data: Data packet 0
[RECEIVER] Sending ACK for sequence number: 0

[RECEIVER] Received packet with sequence number: 1 (Expected: 1)
[RECEIVER] Packet is in order. Data: Data packet 1
[RECEIVER] Sending ACK for sequence number: 1
...
```

### Sender Output
```
[SENDER] Connecting to receiver at 127.0.0.1:8080...
[SENDER] Connected successfully!
[SENDER] Window Size: 4, Max Sequence: 8
[SENDER] Starting Go-Back-N transmission...

[SENDER] Sending packet with sequence number: 0
[SENDER] Sending packet with sequence number: 1
[SENDER] Sending packet with sequence number: 2
[SENDER] Sending packet with sequence number: 3
[SENDER] Received ACK for sequence number: 0
[SENDER] ACK is correct. Moving window forward.

[SENDER] TIMEOUT! Resending window starting from packet 5 (seq: 5)
...
[SENDER] All packets sent and acknowledged successfully!
```

## Key Concepts Demonstrated

1. **Sliding Window Protocol**: Efficient packet transmission with window-based flow control
2. **Error Detection**: Sequence number verification
3. **Timeout Mechanism**: Using `select()` for timeout-based retransmission
4. **Cumulative Acknowledgment**: ACK indicates all packets up to that sequence are received
5. **Go-Back-N Logic**: On error, sender retransmits from the base of the window
6. **Packet Loss Simulation**: Random loss of packets and ACKs for realistic testing

## Configuration

You can modify these constants in the source files:

```c
#define PORT 8080           // Server port
#define WINDOW_SIZE 4       // Sliding window size
#define TIMEOUT_SEC 2       // Timeout in seconds
#define MAX_SEQ 8          // Sequence number range (0-7)
#define PACKET_SIZE 1024   // Maximum packet data size
```

## Technical Details

### Packet Structure
```c
typedef struct {
    int seq_num;              // Sequence number
    int data_len;             // Length of data
    char data[PACKET_SIZE];   // Packet data
} Packet;
```

### ACK Structure
```c
typedef struct {
    int ack_num;  // Acknowledgment number
} Ack;
```

## Testing Scenarios

The implementation simulates various scenarios:
- Normal packet transmission
- Packet loss (sender-to-receiver)
- ACK loss (receiver-to-sender)
- Packet corruption
- Timeout and retransmission
- Out-of-order packet delivery

## Learning Outcomes

- Understanding sliding window protocols
- TCP socket programming in C
- Timeout mechanisms using `select()`
- Error handling in network protocols
- Flow control and reliability mechanisms
- Sequence number management with modulo arithmetic

## References

- Computer Networks by Andrew S. Tanenbaum
- Go-Back-N ARQ Protocol
- TCP/IP Socket Programming

## Notes

- The implementation uses TCP as the transport layer, with GBN logic implemented at the application layer
- Random packet/ACK loss is simulated to demonstrate the protocol's error recovery mechanisms
- The protocol demonstrates cumulative acknowledgment behavior
- Window size and sequence number range can be adjusted for different scenarios
