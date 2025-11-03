#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8053
#define BUFFER_SIZE 1024
#define MAX_RECORDS 100
#define MAX_DOMAIN_LEN 256
#define MAX_IP_LEN 16

// Structure to store DNS records
typedef struct {
    char domain[MAX_DOMAIN_LEN];
    char ip[MAX_IP_LEN];
} DNSRecord;

DNSRecord dns_table[MAX_RECORDS];
int record_count = 0;

// Function to load DNS records from file
int load_dns_records(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening DNS records file");
        return -1;
    }

    char line[BUFFER_SIZE];
    record_count = 0;

    while (fgets(line, sizeof(line), file) != NULL && record_count < MAX_RECORDS) {
        // Skip comments and empty lines
        if (line[0] == '#' || line[0] == '\n') {
            continue;
        }

        // Parse domain and IP
        if (sscanf(line, "%s %s", dns_table[record_count].domain, 
                   dns_table[record_count].ip) == 2) {
            printf("Loaded: %s -> %s\n", dns_table[record_count].domain, 
                   dns_table[record_count].ip);
            record_count++;
        }
    }

    fclose(file);
    printf("\nTotal DNS records loaded: %d\n\n", record_count);
    return record_count;
}

// Function to lookup domain in DNS table
const char* lookup_domain(const char *domain) {
    for (int i = 0; i < record_count; i++) {
        if (strcmp(dns_table[i].domain, domain) == 0) {
            return dns_table[i].ip;
        }
    }
    return NULL;
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    // Load DNS records from file
    if (load_dns_records("dns_records.txt") < 0) {
        fprintf(stderr, "Failed to load DNS records\n");
        exit(EXIT_FAILURE);
    }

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

    // Bind socket
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(server_fd, 5) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("DNS Server is running on port %d...\n", PORT);
    printf("Waiting for DNS queries...\n\n");

    // Accept and handle client connections
    while (1) {
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("Accept failed");
            continue;
        }

        printf("Client connected from %s:%d\n", 
               inet_ntoa(client_addr.sin_addr), 
               ntohs(client_addr.sin_port));

        // Receive DNS query
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_fd, buffer, BUFFER_SIZE - 1, 0);
        
        if (bytes_received < 0) {
            perror("Receive failed");
            close(client_fd);
            continue;
        }

        // Remove newline if present
        buffer[strcspn(buffer, "\n")] = 0;
        
        printf("DNS Query received: %s\n", buffer);

        // Lookup domain
        const char *ip_address = lookup_domain(buffer);
        
        if (ip_address != NULL) {
            snprintf(response, BUFFER_SIZE, "RESOLVED: %s -> %s", buffer, ip_address);
            printf("Response: %s\n\n", response);
        } else {
            snprintf(response, BUFFER_SIZE, "NOT FOUND: Domain %s not in DNS records", buffer);
            printf("Response: Domain not found\n\n");
        }

        // Send response to client
        if (send(client_fd, response, strlen(response), 0) < 0) {
            perror("Send failed");
        }

        close(client_fd);
    }

    close(server_fd);
    return 0;
}
