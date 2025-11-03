#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8053
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock_fd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char *domain;

    // Check command line arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <domain_name>\n", argv[0]);
        fprintf(stderr, "Example: %s google.com\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    domain = argv[1];

    // Create socket
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    // Convert IPv4 address from text to binary
    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        perror("Invalid address");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    // Connect to server
    printf("Connecting to DNS server...\n");
    if (connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    printf("Connected to DNS server\n");
    printf("Querying domain: %s\n", domain);

    // Send DNS query
    if (send(sock_fd, domain, strlen(domain), 0) < 0) {
        perror("Send failed");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    // Receive response
    memset(buffer, 0, BUFFER_SIZE);
    int bytes_received = recv(sock_fd, buffer, BUFFER_SIZE - 1, 0);
    
    if (bytes_received < 0) {
        perror("Receive failed");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    // Display response
    printf("\nDNS Server Response:\n");
    printf("%s\n", buffer);

    close(sock_fd);
    return 0;
}
