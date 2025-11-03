#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>

#define PORT 13
#define BUFFER_SIZE 1024
#define TIMEOUT_SEC 5

int main(int argc, char *argv[]) {
    int client_fd;
    struct sockaddr_in server_addr;
    socklen_t server_len;
    char buffer[BUFFER_SIZE];
    char request[] = "GET_DAYTIME";
    int bytes_received;
    char *server_ip;
    struct timeval timeout;
    
    // Check command line arguments
    if (argc != 2) {
        printf("Usage: %s <server_ip>\n", argv[0]);
        printf("Example: %s 127.0.0.1\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    
    server_ip = argv[1];
    
    // Create UDP socket
    client_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (client_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    // Set socket timeout for receiving
    timeout.tv_sec = TIMEOUT_SEC;
    timeout.tv_usec = 0;
    if (setsockopt(client_fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
        perror("Setsockopt failed");
        close(client_fd);
        exit(EXIT_FAILURE);
    }
    
    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    
    // Convert IP address from text to binary
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        perror("Invalid address or address not supported");
        close(client_fd);
        exit(EXIT_FAILURE);
    }
    
    // Send request to server (UDP doesn't need connect)
    printf("Sending request to server %s:%d...\n", server_ip, PORT);
    if (sendto(client_fd, request, strlen(request), 0,
               (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Sendto failed");
        close(client_fd);
        exit(EXIT_FAILURE);
    }
    
    printf("Request sent!\n");
    
    // Receive daytime from server
    memset(buffer, 0, BUFFER_SIZE);
    server_len = sizeof(server_addr);
    bytes_received = recvfrom(client_fd, buffer, BUFFER_SIZE - 1, 0,
                              (struct sockaddr *)&server_addr, &server_len);
    
    if (bytes_received < 0) {
        perror("Receive failed (timeout or network error)");
        close(client_fd);
        exit(EXIT_FAILURE);
    } else {
        buffer[bytes_received] = '\0';
        printf("\nReceived daytime from server:\n%s\n", buffer);
    }
    
    // Close socket
    close(client_fd);
    printf("Connection closed.\n");
    
    return 0;
}
