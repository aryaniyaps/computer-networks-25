#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 13
#define BUFFER_SIZE 1024

int main() {
    int server_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;
    char buffer[BUFFER_SIZE];
    char response[BUFFER_SIZE];
    time_t current_time;
    int bytes_received;
    
    // Create UDP socket
    server_fd = socket(AF_INET, SOCK_DGRAM, 0);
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
    
    printf("Daytime UDP server listening on port %d...\n", PORT);
    
    while (1) {
        client_len = sizeof(client_addr);
        memset(buffer, 0, BUFFER_SIZE);
        
        // Receive request from client (UDP doesn't need accept)
        bytes_received = recvfrom(server_fd, buffer, BUFFER_SIZE - 1, 0,
                                  (struct sockaddr *)&client_addr, &client_len);
        
        if (bytes_received < 0) {
            perror("Recvfrom failed");
            continue;
        }
        
        buffer[bytes_received] = '\0';
        printf("Received request from %s:%d - Message: '%s'\n", 
               inet_ntoa(client_addr.sin_addr), 
               ntohs(client_addr.sin_port),
               buffer);
        
        // Get current time
        current_time = time(NULL);
        
        // Format time string
        snprintf(response, BUFFER_SIZE, "%s", ctime(&current_time));
        
        // Send daytime to client
        if (sendto(server_fd, response, strlen(response), 0,
                   (struct sockaddr *)&client_addr, client_len) < 0) {
            perror("Sendto failed");
        } else {
            printf("Sent daytime: %s\n", response);
        }
    }
    
    close(server_fd);
    return 0;
}
