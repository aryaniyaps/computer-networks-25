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
#define TIMEOUT_SEC 5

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
    char buffer[BUFFER_SIZE];
    int number;

    if (argc != 3) {
        printf("Usage: %s <server_ip> <number>\n", argv[0]);
        printf("Example: %s 127.0.0.1 5\n", argv[0]);
        return -1;
    }

    number = atoi(argv[2]);

    // Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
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
        return -1;
    }

    printf("Sending request to server %s:%d\n", argv[1], PORT);
    printf("Number to calculate factorial: %d\n", number);

    // Send number to server
    sprintf(buffer, "%d", number);
    sendto(sockfd, buffer, strlen(buffer), 0,
           (struct sockaddr *)&server_addr, server_len);

    printf("Request sent, waiting for response...\n");

    // Receive factorial result from server
    int n = recvfrom(sockfd, buffer, BUFFER_SIZE - 1, 0,
                    (struct sockaddr *)&server_addr, &server_len);
    
    if (n < 0) {
        perror("recvfrom failed (timeout or error)");
        close(sockfd);
        return -1;
    }

    buffer[n] = '\0';

    // Display result
    printf("\n");
    if (strncmp(buffer, "ERROR:", 6) == 0) {
        printf("%s\n", buffer);
    } else {
        printf("Factorial of %d = %s\n", number, buffer);
    }

    close(sockfd);
    return 0;
}
