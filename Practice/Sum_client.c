#include<stdio.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<netinet/in.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<string.h>
#define MAXSIZE 50

main()
{
int sockfd,retval;
int recedbytes,sentbytes;
struct sockaddr_in serveraddr;
char buff[MAXSIZE];
int s=0; 

sockfd=socket(AF_INET,SOCK_STREAM,0);
if(sockfd==-1)
{
printf("\nSocket Creation Error");

}
printf("%i",sockfd);

serveraddr.sin_family=AF_INET;
serveraddr.sin_port=htons(3388);
serveraddr.sin_addr.s_addr=inet_addr("127.0.0.1");

retval=connect(sockfd,(struct sockaddr*)&serveraddr,sizeof(serveraddr));
if(retval==-1){
printf("Connection error");
}

//code
int a,b;
printf("Enter the value of a and b: ");
scanf("%d %d",&a,&b);

send(sockfd, &a, sizeof(a),0);
send(sockfd, &b, sizeof(b),0);

recv(sockfd,&s, sizeof(s),0);

printf("Sum of a and b is: %d", s);
close(sockfd);
}
