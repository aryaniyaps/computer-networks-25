#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_FILENAME 256

// Packet structure for file transfer
typedef struct {
    unsigned int seq_num;     // Sequence number
    unsigned int total_packets; // Total number of packets
    unsigned int data_len;    // Length of data in this packet
    char data[BUFFER_SIZE];   // File data
} FilePacket;

// ACK packet structure
typedef struct {
    unsigned int seq_num;     // Sequence number being acknowledged
    char status;              // 'A' for ACK, 'N' for NACK
} AckPacket;

int main() {
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char filename[MAX_FILENAME];
    FILE *file = NULL;
    FilePacket packet;
    AckPacket ack;
    unsigned int expected_seq = 0;
    unsigned int total_packets = 0;
    unsigned int received_packets = 0;

    // Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("UDP File Transfer Server listening on port %d\n", PORT);

    while (1) {
        // First, receive the filename
        int n = recvfrom(sockfd, filename, MAX_FILENAME - 1, 0,
                        (struct sockaddr *)&client_addr, &client_len);
        if (n <= 0) {
            continue;
        }
        filename[n] = '\0';

        // Send ACK for filename
        ack.seq_num = 0;
        ack.status = 'A';
        sendto(sockfd, &ack, sizeof(ack), 0,
               (struct sockaddr *)&client_addr, client_len);

        printf("Receiving file: %s from %s:%d\n", filename,
               inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Open file for writing
        file = fopen(filename, "wb");
        if (!file) {
            perror("Failed to create file");
            continue;
        }

        expected_seq = 0;
        total_packets = 0;
        received_packets = 0;

        // Receive file packets
        while (1) {
            n = recvfrom(sockfd, &packet, sizeof(packet), 0,
                        (struct sockaddr *)&client_addr, &client_len);
            
            if (n <= 0) {
                break;
            }

            // Store total_packets from first packet
            if (total_packets == 0) {
                total_packets = packet.total_packets;
            }

            printf("Received packet %u of %u (expected: %u, size: %u bytes)\n",
                   packet.seq_num, packet.total_packets, expected_seq, packet.data_len);

            // Check if this is the expected packet
            if (packet.seq_num == expected_seq) {
                // Write data to file
                fwrite(packet.data, 1, packet.data_len, file);
                
                // Send ACK
                ack.seq_num = packet.seq_num;
                ack.status = 'A';
                sendto(sockfd, &ack, sizeof(ack), 0,
                       (struct sockaddr *)&client_addr, client_len);

                expected_seq++;
                received_packets++;

                // Check if we've received all packets
                if (received_packets >= total_packets) {
                    printf("File transfer complete: %u packets received\n", received_packets);
                    break;
                }
            } else {
                // Send NACK for out-of-order packet
                ack.seq_num = expected_seq;
                ack.status = 'N';
                sendto(sockfd, &ack, sizeof(ack), 0,
                       (struct sockaddr *)&client_addr, client_len);
                printf("Out of order packet. Expected: %u, Got: %u\n", 
                       expected_seq, packet.seq_num);
            }
        }

        fclose(file);
        printf("File '%s' saved successfully\n\n", filename);
    }

    close(sockfd);
    return 0;
}
