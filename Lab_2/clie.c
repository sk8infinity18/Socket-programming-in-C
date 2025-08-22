#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAXSIZE 100
#define PORT 3388

int main() {
    int sockfd;
    struct sockaddr_in serveraddr;
    char buffer[MAXSIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Socket creation error");
        exit(1);
    }

    // Setup server address
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sockfd, (struct sockaddr*)&serveraddr, sizeof(serveraddr)) == -1) {
        perror("Connection error");
        close(sockfd);
        exit(1);
    }

    // Get filename and word from user
    char filename[100], search_word[100];
    printf("Enter file name: ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = '\0'; // ✅ FIXED gets()

    printf("Enter word: ");
    fgets(search_word, sizeof(search_word), stdin);
    search_word[strcspn(search_word, "\n")] = '\0'; // ✅ FIXED gets()

    // Send filename and search word to server
    send(sockfd, filename, sizeof(filename), 0);
    send(sockfd, search_word, sizeof(search_word), 0);

    // Receive matching lines from server
    printf("\nMatching lines:\n");
    while (1) {
        ssize_t bytes_received = recv(sockfd, buffer, sizeof(buffer) - 1, 0);
        if (bytes_received <= 0) {
            break;
        }
        buffer[bytes_received] = '\0'; // Null terminate
        printf("%s", buffer);
    }

    printf("\nSearch completed.\n");
    close(sockfd);
    return 0;
}
