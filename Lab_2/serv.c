#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAXSIZE 100
#define PORT 3388

int main() {
    int sockfd, newsockfd;
    socklen_t actuallen;
    struct sockaddr_in serveraddr, clientaddr;
    char buff[MAXSIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Socket creation error");
        exit(1);
    }

    // Setup server address
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    serveraddr.sin_addr.s_addr = INADDR_ANY; // ✅ FIXED

    // Bind
    if (bind(sockfd, (struct sockaddr*)&serveraddr, sizeof(serveraddr)) == -1) {
        perror("Binding error");
        close(sockfd);
        exit(1);
    }

    // Listen
    if (listen(sockfd, 1) == -1) {
        perror("Listen error");
        close(sockfd);
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);
    
    // Accept client connection
    actuallen = sizeof(clientaddr);
    newsockfd = accept(sockfd, (struct sockaddr*)&clientaddr, &actuallen);
    if (newsockfd == -1) {
        perror("Accept error");
        close(sockfd);
        exit(1);
    }

    // Receive filename and word
    char filename[100], search_word[100];
    recv(newsockfd, filename, sizeof(filename), 0);
    recv(newsockfd, search_word, sizeof(search_word), 0);
    printf("Client requested file: %s\nSearching for: %s\n", filename, search_word);

    FILE *ptr = fopen(filename, "r");
    if (!ptr) {
        char err_msg[] = "File not found!";
        send(newsockfd, err_msg, sizeof(err_msg), 0);
        close(newsockfd);
        close(sockfd);
        exit(1);
    }

    // Search for word in file
    char line[256];
    int found = 0;
    while (fgets(line, sizeof(line), ptr) != NULL) {
        if (strstr(line, search_word) != NULL) {
            send(newsockfd, line, strlen(line), 0); // Send matching line
            found = 1;
        }
    }

    // If no match found, send "Not found!"
    if (!found) {
        char res[] = "Not found!";
        send(newsockfd, res, sizeof(res), 0);
    }

    // Clean up
    fclose(ptr);
    close(newsockfd);
    close(sockfd);
    return 0;
}
