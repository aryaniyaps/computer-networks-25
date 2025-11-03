# DNS Mock Server and Client (TCP)

A simple DNS mock implementation using C socket programming with TCP protocol. The server reads DNS records from a text file and responds to client queries.

## Features

- **TCP-based communication** between client and server
- **File-based DNS records** stored in `dns_records.txt`
- **Command-line query interface** for the client
- **Simple query-response protocol** for domain name resolution

## Files

- `server.c` - DNS server implementation
- `client.c` - DNS client implementation
- `dns_records.txt` - Mock DNS database with domain-to-IP mappings
- `Makefile` - Build configuration

## DNS Records Format

The `dns_records.txt` file contains DNS records in the following format:
```
domain_name IP_address
```

Example:
```
google.com 142.250.190.46
facebook.com 157.240.241.35
github.com 140.82.121.4
```

Lines starting with `#` are treated as comments.

## Building

To compile both server and client:
```bash
make
```

To compile individually:
```bash
make server
make client
```

To clean build artifacts:
```bash
make clean
```

## Usage

### Running the Server

1. Ensure `dns_records.txt` exists in the same directory
2. Start the server:
```bash
./server
```

The server will:
- Load DNS records from `dns_records.txt`
- Listen on port 8053
- Wait for client connections
- Process DNS queries and send responses

### Running the Client

The client accepts the domain name as a command-line argument:
```bash
./client <domain_name>
```

Examples:
```bash
./client google.com
./client github.com
./client example.com
```

The client will:
- Connect to the DNS server on localhost:8053
- Send the domain query
- Display the server's response (IP address or "not found")

## Example Session

**Terminal 1 (Server):**
```
$ ./server
Loaded: google.com -> 142.250.190.46
Loaded: facebook.com -> 157.240.241.35
Loaded: github.com -> 140.82.121.4
...
Total DNS records loaded: 15

DNS Server is running on port 8053...
Waiting for DNS queries...

Client connected from 127.0.0.1:54321
DNS Query received: github.com
Response: RESOLVED: github.com -> 140.82.121.4
```

**Terminal 2 (Client):**
```
$ ./client github.com
Connecting to DNS server...
Connected to DNS server
Querying domain: github.com

DNS Server Response:
RESOLVED: github.com -> 140.82.121.4
```

## Protocol Details

- **Transport:** TCP
- **Port:** 8053
- **Query Format:** Plain text domain name
- **Response Format:** 
  - Success: `RESOLVED: <domain> -> <IP>`
  - Failure: `NOT FOUND: Domain <domain> not in DNS records`

## Adding More DNS Records

Edit `dns_records.txt` and add entries in the format:
```
domain_name IP_address
```

Then restart the server to load the new records.

## Notes

- The server handles one client connection at a time (sequential processing)
- The server must be running before starting the client
- Both programs use localhost (127.0.0.1) for communication
- The client terminates after receiving a response
- The server runs indefinitely until manually stopped (Ctrl+C)
