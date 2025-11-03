#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int client_socket;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char message[BUFFER_SIZE];
    
    // Create socket
    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    printf("Client socket created successfully\n");
    
    // Configure server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    
    // Convert IPv4 address from text to binary
    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        perror("Invalid address");
        close(client_socket);
        exit(EXIT_FAILURE);
    }
    
    // Connect to server
    if (connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(client_socket);
        exit(EXIT_FAILURE);
    }
    printf("Connected to server at 127.0.0.1:%d\n", PORT);
    printf("Type 'exit' to quit\n\n");
    
    // Two-way communication loop
    while (1) {
        // Send message to server
        printf("Client: ");
        fgets(message, BUFFER_SIZE, stdin);
        
        if (send(client_socket, message, strlen(message), 0) < 0) {
            perror("Send failed");
            break;
        }
        
        // Check if client wants to exit
        if (strcmp(message, "exit\n") == 0 || strcmp(message, "exit") == 0) {
            printf("Client exiting...\n");
            break;
        }
        
        // Receive response from server
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytes_received <= 0) {
            if (bytes_received == 0) {
                printf("Server disconnected\n");
            } else {
                perror("Receive failed");
            }
            break;
        }
        
        buffer[bytes_received] = '\0';
        printf("Server: %s\n", buffer);
        
        // Check if server wants to exit
        if (strcmp(buffer, "exit\n") == 0 || strcmp(buffer, "exit") == 0) {
            printf("Server requested to exit. Closing connection...\n");
            break;
        }
    }
    
    // Close socket
    close(client_socket);
    printf("Client closed\n");
    
    return 0;
}
