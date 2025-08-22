#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<netinet/in.h>
#define MAXSIZE 90

typedef struct Book{
    int id;
    char title[100];
    char author[100];
    int totp;
    char publisher[100];
}Book;

int count=5;
Book lib[10] = {
    {1, "Harry Potter", "J.K. Rowling", 400, "Sooraj Publishers"},
    {2, "The Hobbit", "J.R.R. Tolkien", 310, "HarperCollins"},
    {3, "1984", "George Orwell", 328, "Secker & Warburg"},
    {4, "To Kill a Mockingbird", "Harper Lee", 281, "J.B. Lippincott & Co."},
    {5, "The Great Gatsby", "F. Scott Fitzgerald", 180, "Charles Scribner's Sons"}
};


main()
{
int sockfd,newsockfd,retval;
socklen_t actuallen;
struct sockaddr_in serveraddr,clientaddr;

char buff[MAXSIZE];
sockfd=socket(AF_INET,SOCK_STREAM,0);

if(sockfd==-1)
{
printf("\nSocket creation error");
}

serveraddr.sin_family=AF_INET;
serveraddr.sin_port=htons(3388);
serveraddr.sin_addr.s_addr=htons(INADDR_ANY);
retval=bind(sockfd,(struct sockaddr*)&serveraddr,sizeof(serveraddr));
if(retval==1)
{
printf("Binding error");
close(sockfd);
}

retval=listen(sockfd,1);
if(retval==-1)
{
close(sockfd);
}

actuallen=sizeof(clientaddr);
newsockfd=accept(sockfd,(struct sockaddr*)&clientaddr,&actuallen);


if(newsockfd==-1){
close(sockfd);
}
//code
while (1){

int c;
recv(newsockfd, &c, sizeof(c), 0);
printf("Option choosen: %d\n", c);

int id;
char title[100];
char author[100];
int totp;
char publisher[100];

switch (c)
{
case 1:
    printf("Recieving details...\n");
    
    recv(newsockfd, &id, sizeof(id), 0);
    recv(newsockfd, title, sizeof(title), 0);
    recv(newsockfd, author, sizeof(author), 0);
    recv(newsockfd, &totp, sizeof(totp), 0);
    recv(newsockfd, publisher, sizeof(publisher), 0);

    lib[count].id=id;
    strcpy(lib[count].title,title);
    strcpy(lib[count].author,author);
    lib[count].totp=totp;
    strcpy(lib[count].publisher,publisher);
    count++;
    printf("Book added!");
    break;

    case 2:
    printf("Recieving id...\n");
    recv(newsockfd, &id, sizeof(id), 0);
    for (int i = 0; i < count; i++){
        if (id== lib[i].id){
            for (int j=i; j < count-1; j++){
                lib[j]=lib[j+1];
            }
            count--;
            printf("Book deleted!\n");
            break;
        }
    }
    break;
    case 3:
    send(newsockfd, lib, sizeof(lib),0);
    send(newsockfd, &count, sizeof(count),0);
    printf("Details sent!");
    break;
default:    
    printf("Enter valid option!");
    break;
}

}
close(sockfd);
close(newsockfd);
}

