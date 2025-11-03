#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <errno.h>
#include <time.h>

#define PORT 8080
#define WINDOW_SIZE 4
#define TIMEOUT_SEC 2
#define MAX_SEQ 8  // Sequence numbers 0-7
#define PACKET_SIZE 1024

typedef struct {
    int seq_num;
    int data_len;
    char data[PACKET_SIZE];
} Packet;

typedef struct {
    int ack_num;
} Ack;

// Function to simulate packet loss (10% probability)
int should_drop_packet() {
    return (rand() % 10) == 0;
}

// Function to send packet
int send_packet(int sockfd, Packet *packet) {
    printf("[SENDER] Sending packet with sequence number: %d\n", packet->seq_num);
    
    if (send(sockfd, packet, sizeof(Packet), 0) < 0) {
        perror("Send failed");
        return -1;
    }
    return 0;
}

// Function to receive ACK with timeout
int receive_ack(int sockfd, Ack *ack, int timeout_sec) {
    fd_set readfds;
    struct timeval timeout;
    
    FD_ZERO(&readfds);
    FD_SET(sockfd, &readfds);
    
    timeout.tv_sec = timeout_sec;
    timeout.tv_usec = 0;
    
    int result = select(sockfd + 1, &readfds, NULL, NULL, &timeout);
    
    if (result < 0) {
        perror("Select error");
        return -1;
    } else if (result == 0) {
        // Timeout
        return 0;
    } else {
        if (recv(sockfd, ack, sizeof(Ack), 0) < 0) {
            perror("Receive failed");
            return -1;
        }
        return 1;
    }
}

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char *server_ip = "127.0.0.1";
    
    if (argc > 1) {
        server_ip = argv[1];
    }
    
    srand(time(NULL));
    
    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        perror("Invalid address");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    
    // Connect to receiver
    printf("[SENDER] Connecting to receiver at %s:%d...\n", server_ip, PORT);
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }
    
    printf("[SENDER] Connected successfully!\n");
    printf("[SENDER] Window Size: %d, Max Sequence: %d\n", WINDOW_SIZE, MAX_SEQ);
    
    // Generate test data (simulate sending 20 packets)
    int total_packets = 20;
    Packet packets[total_packets];
    
    for (int i = 0; i < total_packets; i++) {
        packets[i].seq_num = i % MAX_SEQ;
        sprintf(packets[i].data, "Data packet %d", i);
        packets[i].data_len = strlen(packets[i].data);
    }
    
    // Go-Back-N protocol
    int base = 0;  // Base of the window
    int next_seq = 0;  // Next sequence number to send
    int ack_expected = 0;
    
    printf("\n[SENDER] Starting Go-Back-N transmission...\n\n");
    
    while (base < total_packets) {
        // Send all packets in the current window
        while (next_seq < base + WINDOW_SIZE && next_seq < total_packets) {
            send_packet(sockfd, &packets[next_seq]);
            next_seq++;
        }
        
        // Wait for ACK
        Ack ack;
        int result = receive_ack(sockfd, &ack, TIMEOUT_SEC);
        
        if (result > 0) {
            // ACK received
            printf("[SENDER] Received ACK for sequence number: %d\n", ack.ack_num);
            
            // Check if it's the expected ACK
            if (ack.ack_num == packets[base].seq_num) {
                printf("[SENDER] ACK is correct. Moving window forward.\n");
                base++;
                ack_expected = (ack_expected + 1) % MAX_SEQ;
            } else if (ack.ack_num > packets[base].seq_num || 
                      (ack.ack_num < packets[base].seq_num && packets[base].seq_num > MAX_SEQ - WINDOW_SIZE)) {
                // Handle cumulative ACK (ACK for packets ahead)
                int old_base = base;
                while (base < total_packets && packets[base].seq_num != ack.ack_num) {
                    base++;
                }
                if (base < total_packets && packets[base].seq_num == ack.ack_num) {
                    base++;
                    printf("[SENDER] Cumulative ACK received. Advanced window by %d packets.\n", base - old_base);
                }
            } else {
                printf("[SENDER] Received duplicate or out-of-order ACK. Ignoring.\n");
            }
        } else if (result == 0) {
            // Timeout occurred
            printf("[SENDER] TIMEOUT! Resending window starting from packet %d (seq: %d)\n", 
                   base, packets[base].seq_num);
            next_seq = base;  // Go back to base
        } else {
            // Error
            printf("[SENDER] Error receiving ACK\n");
            break;
        }
        
        printf("\n");
    }
    
    printf("[SENDER] All packets sent and acknowledged successfully!\n");
    
    // Send termination packet (seq_num = -1)
    Packet term_packet;
    term_packet.seq_num = -1;
    term_packet.data_len = 0;
    send(sockfd, &term_packet, sizeof(Packet), 0);
    
    close(sockfd);
    return 0;
}
