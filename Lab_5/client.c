#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 3000
#define MAXLINE 1024

int main() {
    int sockfd;
    struct sockaddr_in servaddr;
    char buffer[MAXLINE];
    char message[MAXLINE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Define server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");  // Localhost

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("Connection failed");
        exit(1);
    }

    printf("Connected to server...\n");

    // Ask user for input instead of using argv
    printf("Enter message (InstituteOf/Technology): ");
    fgets(message, MAXLINE, stdin);
    message[strcspn(message, "\n")] = 0;  // Remove newline character

    // Send message
    send(sockfd, message, strlen(message), 0);

    // Receive response
    int n = recv(sockfd, buffer, MAXLINE, 0);
    if (n > 0) {
        buffer[n] = '\0';
        printf("Response from server: %s\n", buffer);
    } else {
        printf("No response from server.\n");
    }

    close(sockfd);
    return 0;
}

