#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<netinet/in.h>
#include<arpa/inet.h>  // Added for inet_addr
#include<sys/stat.h>
#include<fcntl.h>
#include<string.h>
#define MAXSIZE 50

typedef struct course{
    char cname[100];
    char subcode[100];
    int marks;
} co;

int main()  // Changed return type to int
{
    int sockfd, retval;
    int recedbytes, sentbytes;
    struct sockaddr_in serveraddr;
    char buff[MAXSIZE];
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd == -1)
    {
        printf("\nSocket Creation Error");
        return -1;  // Added return statement
    }
    
    printf("Socket created: %i\n", sockfd);
    
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(3388);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    
    retval = connect(sockfd, (struct sockaddr*)&serveraddr, sizeof(serveraddr));
    if(retval == -1)
    {
        printf("Connection error");
        close(sockfd);  // Close socket before exiting
        return -1;  // Added return statement
    }

    printf("Connected to server!\n\n");
    printf("Welcome to Student Database!\n");
    printf("Enter your choice: \n1. Reg no\n2. Name of the student\n3. Subcode\n");
    
    int c;
    scanf("%d", &c);
    // Clear input buffer
    // while (getchar() != '\n');
    
    // Send choice to server
    send(sockfd, &c, sizeof(c), 0);

    char name[100];
    char addr[100];
    int reg;
    char dept[100];
    int sem;
    int marks;
    co courses[3];
    int cpid;
    
    switch(c){
        case 1: 
            printf("Enter reg no: ");
            scanf("%d", &reg);
            
            send(sockfd, &reg, sizeof(reg), 0);
            
            // Receive name and address
            recv(sockfd, name, sizeof(name), 0);
            recv(sockfd, addr, sizeof(addr), 0);
            recv(sockfd, &cpid, sizeof(cpid), 0);
            
            printf("\nName: %s\n", name);
            printf("Address: %s\n", addr);
            break;
            
        case 2:
            printf("Enter name: ");
            fgets(name, sizeof(name), stdin);  // Changed gets() to fgets() for safety
            // Remove trailing newline
            name[strcspn(name, "\n")] = 0;
            
            send(sockfd, name, sizeof(name), 0);
            
            // Receive details
            recv(sockfd, dept, sizeof(dept), 0);
            recv(sockfd, &sem, sizeof(sem), 0);
            recv(sockfd, &cpid, sizeof(cpid), 0);
            
            printf("\nDepartment: %s\n", dept);
            printf("Semester: %d\n", sem);
            break;
            
        case 3:
            printf("Enter subcode: ");
            scanf("%s", buff);  // Using buff instead of s which wasn't declared
            
            send(sockfd, buff, sizeof(buff), 0);
            
            // Receive marks
            recv(sockfd, &marks, sizeof(marks), 0);
            recv(sockfd, &cpid, sizeof(cpid), 0);
            
            printf("\nMarks obtained: %d\n", marks);
            break;
            
        default:
            printf("Invalid choice!\n");
            break;
    }
    
    printf("\nChild process PID: %d\n", cpid);
    printf("Thanks for using Student DB!\n");
    
    close(sockfd);
    return 0;  // Added return statement
}