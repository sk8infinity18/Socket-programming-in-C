#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/wait.h>

#define PORT 3000
#define MAXLINE 1024
#define MAX_CLIENTS 2  // Maximum allowed clients

int client_count = 0;  // Keep track of connected clients
char final_message[MAXLINE] = "Manipal ";  // Start with "Manipal "

void handle_client(int connfd) {
    char buffer[MAXLINE];
    int n;

    // Receive message from client
    n = recv(connfd, buffer, MAXLINE, 0);
    if (n > 0) {
        buffer[n] = '\0';  // Null terminate the received string
        strcat(final_message, buffer);  // Append message to final_message
        strcat(final_message, " ");  // Add space for readability
        printf("Received from client: %s\n", buffer);

        if (client_count == MAX_CLIENTS) {
            // If 2 clients are connected, send final message
            send(connfd, final_message, strlen(final_message), 0);
        } else {
            // If more than 2 clients try to connect, terminate session
            send(connfd, "terminate session", strlen("terminate session"), 0);
        }
    }
    
    close(connfd);  // Close client connection
    exit(0);  // Exit child process
}

int main() {
    int listenfd, connfd;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen;
    pid_t childpid;

    // Create socket
    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Setup server address structure
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;  // Accept connections from any IP
    servaddr.sin_port = htons(PORT);

    // Bind socket
    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("Bind failed");
        exit(1);
    }

    // Listen for client connections
    if (listen(listenfd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        exit(1);
    }

    printf("Server running... waiting for connections.\n");

    while (1) {
        clilen = sizeof(cliaddr);

        // Accept client connection
        connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &clilen);
        if (connfd < 0) {
            perror("Accept failed");
            continue;
        }

        client_count++;  // Increase client count
        printf("Client %d connected.\n", client_count);

        // Create a child process to handle the client
        if ((childpid = fork()) == 0) {
            close(listenfd);  // Child does not need the listening socket
            handle_client(connfd);  // Handle client communication
        }

        close(connfd);  // Parent closes connected socket
    }

    close(listenfd);  // Close the listening socket (not reached)
    return 0;
}

