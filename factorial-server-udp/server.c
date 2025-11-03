#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function to calculate factorial
unsigned long long factorial(int n) {
    if (n < 0) {
        return 0; // Error case
    }
    if (n == 0 || n == 1) {
        return 1;
    }
    
    unsigned long long result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    int number;
    unsigned long long result;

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

    // Bind socket to port
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("UDP Factorial Server listening on port %d\n", PORT);
    printf("Waiting for client requests...\n\n");

    while (1) {
        // Receive number from client
        int n = recvfrom(sockfd, buffer, BUFFER_SIZE - 1, 0,
                        (struct sockaddr *)&client_addr, &client_len);
        
        if (n < 0) {
            perror("recvfrom failed");
            continue;
        }

        buffer[n] = '\0';
        number = atoi(buffer);

        printf("Received request from %s:%d\n", 
               inet_ntoa(client_addr.sin_addr), 
               ntohs(client_addr.sin_port));
        printf("Number received: %d\n", number);

        // Calculate factorial
        if (number < 0) {
            sprintf(buffer, "ERROR: Factorial is not defined for negative numbers");
            printf("Error: Negative number received\n");
        } else if (number > 20) {
            sprintf(buffer, "ERROR: Number too large (max 20 to prevent overflow)");
            printf("Error: Number too large\n");
        } else {
            result = factorial(number);
            sprintf(buffer, "%llu", result);
            printf("Factorial of %d = %llu\n", number, result);
        }

        // Send result back to client
        sendto(sockfd, buffer, strlen(buffer), 0,
               (struct sockaddr *)&client_addr, client_len);
        
        printf("Response sent\n\n");
    }

    close(sockfd);
    return 0;
}
