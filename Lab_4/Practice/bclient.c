#include<stdio.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<netinet/in.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<string.h>
#define MAXSIZE 50
typedef struct Book{
    int id;
    char title[100];
    char author[100];
    int totp;
    char publisher[100];
}Book;

Book lib[10];
int count;
main()
{
int sockfd,retval;
int recedbytes,sentbytes;
struct sockaddr_in serveraddr;
char buff[MAXSIZE];
sockfd=socket(AF_INET,SOCK_STREAM,0);
if(sockfd==-1)
{
printf("\nSocket Creation Error");

}
serveraddr.sin_family=AF_INET;
serveraddr.sin_port=htons(3388);
serveraddr.sin_addr.s_addr=inet_addr("127.0.0.1");
retval=connect(sockfd,(struct sockaddr*)&serveraddr,sizeof(serveraddr));
if(retval==-1)
{
printf("Connection error");

}
//code
printf("Welcome to The Library!");
while(1){
printf("Choose your option: \n1. Add\n2. Delete\n3. Display All\n4. Search the book\n");

int c;
scanf("%d", &c);
send(sockfd, &c, sizeof(c), 0);

int id;
char title[100];
char author[100];
int totp;
char publisher[100];

switch (c){
case 1:
    printf("Enter the details of the book to be added: ");
    scanf("%d %s %s %d %s", &id,title,author,&totp, publisher);
    send(sockfd, &id, sizeof(id), 0);
    send(sockfd, title, sizeof(title), 0);
    send(sockfd, author, sizeof(author), 0);
    send(sockfd, &totp, sizeof(totp), 0);
    send(sockfd, publisher, sizeof(publisher), 0);
    break;

    case 2:
    printf("Enter the id of the book to be deleted: ");
    scanf("%d", &id);
    send(sockfd, &id, sizeof(id), 0);
    break;

    case 3:
       // Receive book list
       recv(sockfd, lib, sizeof(lib), 0);
       recv(sockfd, &count, sizeof(count), 0);

       printf("\nLibrary Books:\n");
       for (int i = 0; i < count; i++) {
           printf("Book %d:\n", i + 1);
           printf("ID: %d\n", lib[i].id);
           printf("Title: %s\n", lib[i].title);
           printf("Author: %s\n", lib[i].author);
           printf("Total Pages: %d\n", lib[i].totp);
           printf("Publisher: %s\n\n", lib[i].publisher);
       }
    break;
default:
    printf("Enter valid option!");
    break;
}
}
close(sockfd);
}
