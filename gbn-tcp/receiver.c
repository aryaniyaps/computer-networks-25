#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <time.h>

#define PORT 8080
#define PACKET_SIZE 1024
#define MAX_SEQ 8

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

// Function to send ACK
int send_ack(int sockfd, int ack_num) {
    Ack ack;
    ack.ack_num = ack_num;
    
    // Simulate ACK loss occasionally
    if (should_drop_packet()) {
        printf("[RECEIVER] Simulating ACK loss for sequence %d\n", ack_num);
        return 0;
    }
    
    printf("[RECEIVER] Sending ACK for sequence number: %d\n", ack_num);
    
    if (send(sockfd, &ack, sizeof(Ack), 0) < 0) {
        perror("Send ACK failed");
        return -1;
    }
    return 0;
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;
    
    srand(time(NULL));
    
    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    // Set socket options to reuse address
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("Setsockopt failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    
    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    
    // Bind socket to address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    
    // Listen for connections
    if (listen(server_fd, 1) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    
    printf("[RECEIVER] Listening on port %d...\n", PORT);
    
    // Accept connection
    client_len = sizeof(client_addr);
    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd < 0) {
        perror("Accept failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    
    printf("[RECEIVER] Sender connected!\n");
    printf("[RECEIVER] Starting Go-Back-N reception...\n\n");
    
    int expected_seq = 0;  // Expected sequence number
    int packets_received = 0;
    
    while (1) {
        Packet packet;
        int bytes_received = recv(client_fd, &packet, sizeof(Packet), 0);
        
        if (bytes_received <= 0) {
            printf("[RECEIVER] Connection closed by sender\n");
            break;
        }
        
        // Check for termination packet
        if (packet.seq_num == -1) {
            printf("[RECEIVER] Termination packet received. Closing connection.\n");
            break;
        }
        
        printf("[RECEIVER] Received packet with sequence number: %d (Expected: %d)\n", 
               packet.seq_num, expected_seq);
        
        // Simulate packet corruption/loss (5% probability)
        if (should_drop_packet() && rand() % 2) {
            printf("[RECEIVER] Simulating packet corruption/loss. Discarding packet.\n");
            // Send ACK for last correctly received packet
            if (packets_received > 0) {
                send_ack(client_fd, (expected_seq - 1 + MAX_SEQ) % MAX_SEQ);
            }
            printf("\n");
            continue;
        }
        
        // Check if it's the expected packet
        if (packet.seq_num == expected_seq) {
            printf("[RECEIVER] Packet is in order. Data: %s\n", packet.data);
            packets_received++;
            
            // Send ACK
            send_ack(client_fd, packet.seq_num);
            
            // Update expected sequence number
            expected_seq = (expected_seq + 1) % MAX_SEQ;
        } else {
            // Out of order packet - discard and send ACK for last in-order packet
            printf("[RECEIVER] Out of order packet received. Discarding.\n");
            
            // Send ACK for the last correctly received packet
            if (packets_received > 0) {
                int last_ack = (expected_seq - 1 + MAX_SEQ) % MAX_SEQ;
                printf("[RECEIVER] Sending duplicate ACK for sequence number: %d\n", last_ack);
                send_ack(client_fd, last_ack);
            }
        }
        
        printf("\n");
    }
    
    printf("[RECEIVER] Total packets successfully received: %d\n", packets_received);
    
    close(client_fd);
    close(server_fd);
    return 0;
}
