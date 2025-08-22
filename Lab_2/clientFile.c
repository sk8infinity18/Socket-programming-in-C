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
sockfd=socket(AF_INET,SOCK_STREAM,0);
if(sockfd==-1)
{
printf("\nSocket Creation Error");

}

serveraddr.sin_family=AF_INET;
serveraddr.sin_port=htons(3388);
serveraddr.sin_addr.s_addr=inet_addr("127.0.0.1");
retval=connect(sockfd,(struct sockaddr*)&serveraddr,sizeof(serveraddr));
if(retval==-1){
printf("Connection error");
}

//code
char str[100];
char w[100];
printf("Enter file name: ");
scanf("%s", str);

printf("Enter word: ");
scanf("%s", w);
//sending file name
send(sockfd, str,sizeof(str),0);
send(sockfd, w,sizeof(w),0);

char temp[100];

//recieve the result
recv(sockfd, temp, sizeof(temp),0);
puts(temp);

close(sockfd);
}
