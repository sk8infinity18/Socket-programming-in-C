#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<netinet/in.h>
#define MAXSIZE 90

main()
{
int sockfd,newsockfd,retval;
socklen_t actuallen;
int recedbytes,sentbytes;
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


if(newsockfd==-1)
{
close(sockfd);
}

int age, b;
char str[100];

// Receive data from the client
recv(newsockfd, &age, sizeof(age), 0);
recv(newsockfd, &b, sizeof(b), 0);

// Clear buffer before using
memset(str, 0, sizeof(str));

printf("Result sent!\n");

// Process received data
if (b == 420) {  // 420 condition should be checked first
    strcpy(str, "420 allowed nhi hai bhai!");
} 
else if (age < 18) {
    strcpy(str, "You can't drive");
} 
else {
    strcpy(str, "You can drive");
}

// Send response back to client
send(newsockfd, str, sizeof(str), 0);


close(sockfd);
close(newsockfd);
}