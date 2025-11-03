#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_FILENAME 256
#define TIMEOUT_SEC 2
#define MAX_RETRIES 5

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

// Set socket timeout
int set_socket_timeout(int sockfd, int seconds) {
    struct timeval tv;
    tv.tv_sec = seconds;
    tv.tv_usec = 0;
    return setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
}

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    socklen_t server_len = sizeof(server_addr);
    char *filename;
    FILE *file;
    FilePacket packet;
    AckPacket ack;
    unsigned int seq_num = 0;
    unsigned int total_packets = 0;
    int bytes_read;
    int retries;

    if (argc != 3) {
        printf("Usage: %s <server_ip> <filename>\n", argv[0]);
        return -1;
    }

    filename = argv[2];

    // Open file for reading
    file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");
        return -1;
    }

    // Calculate total number of packets
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);
    total_packets = (file_size + BUFFER_SIZE - 1) / BUFFER_SIZE;

    printf("File size: %ld bytes, Total packets: %u\n", file_size, total_packets);

    // Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        fclose(file);
        return -1;
    }

    // Set socket timeout
    set_socket_timeout(sockfd, TIMEOUT_SEC);

    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
        printf("Invalid address/ Address not supported\n");
        close(sockfd);
        fclose(file);
        return -1;
    }

    printf("Sending file: %s to %s:%d\n", filename, argv[1], PORT);

    // Send filename first
    retries = 0;
    while (retries < MAX_RETRIES) {
        sendto(sockfd, filename, strlen(filename), 0,
               (struct sockaddr *)&server_addr, server_len);
        
        // Wait for ACK
        int n = recvfrom(sockfd, &ack, sizeof(ack), 0,
                        (struct sockaddr *)&server_addr, &server_len);
        
        if (n > 0 && ack.status == 'A') {
            printf("Filename acknowledged by server\n");
            break;
        }
        
        retries++;
        printf("Filename ACK timeout, retry %d/%d\n", retries, MAX_RETRIES);
    }

    if (retries >= MAX_RETRIES) {
        printf("Failed to send filename after %d retries\n", MAX_RETRIES);
        close(sockfd);
        fclose(file);
        return -1;
    }

    // Send file packets
    seq_num = 0;
    while ((bytes_read = fread(packet.data, 1, BUFFER_SIZE, file)) > 0) {
        packet.seq_num = seq_num;
        packet.total_packets = total_packets;
        packet.data_len = bytes_read;

        retries = 0;
        while (retries < MAX_RETRIES) {
            // Send packet
            sendto(sockfd, &packet, sizeof(packet), 0,
                   (struct sockaddr *)&server_addr, server_len);
            
            printf("Sent packet %u/%u (%u bytes)\n", 
                   seq_num + 1, total_packets, bytes_read);

            // Wait for ACK
            int n = recvfrom(sockfd, &ack, sizeof(ack), 0,
                            (struct sockaddr *)&server_addr, &server_len);
            
            if (n > 0) {
                if (ack.status == 'A' && ack.seq_num == seq_num) {
                    printf("Packet %u acknowledged\n", seq_num);
                    break;
                } else if (ack.status == 'N') {
                    printf("NACK received for packet %u, expected %u\n", 
                           seq_num, ack.seq_num);
                }
            }
            
            retries++;
            if (retries < MAX_RETRIES) {
                printf("ACK timeout for packet %u, retry %d/%d\n", 
                       seq_num, retries, MAX_RETRIES);
            }
        }

        if (retries >= MAX_RETRIES) {
            printf("Failed to send packet %u after %d retries\n", 
                   seq_num, MAX_RETRIES);
            close(sockfd);
            fclose(file);
            return -1;
        }

        seq_num++;
    }

    fclose(file);
    close(sockfd);
    printf("\nFile transfer complete! Sent %u packets\n", seq_num);

    return 0;
}
