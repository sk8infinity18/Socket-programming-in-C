#include<string.h>
#include<arpa/inet.h>
#include<stdio.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<netinet/in.h>
#include<fcntl.h>
#include<stdlib.h>
#include<sys/stat.h>
#define max 50
int main()
{
	int sockfd,newsockfd,k;
	socklen_t clen;
	int retval;
	struct sockaddr_in serveraddr,clientaddr;
	sockfd=socket(AF_INET,SOCK_DGRAM,0);
	if(sockfd==-1)
	{
		printf("\n Socket creation error");
		exit(0);
	}
	serveraddr.sin_family=AF_INET;
	serveraddr.sin_port=htons(3200);
	serveraddr.sin_addr.s_addr=inet_addr("127.0.0.1");
	
	clientaddr.sin_family=AF_INET;
	clientaddr.sin_port=htons(3201);
	clientaddr.sin_addr.s_addr=inet_addr("127.0.0.1");
	retval=bind(sockfd,(struct sockaddr *)&serveraddr,sizeof(serveraddr));
	if(retval==-1)
	{
		printf("\n Binding error");
		close(sockfd);
	 	exit(0);
	}
	clen=sizeof(clientaddr);
	//code
	

	char str[100];
	recvfrom(sockfd, str, sizeof(str), 0, (struct sockaddr *)&clientaddr,&clen);

	FILE* ptr= fopen(str, "r");
    char buff[100];
	// while (fgets(buff, sizeof(buff), ptr)){
	// 	printf("%s ", buff);
	// }
    
	while (fscanf(ptr, "%s", buff)!=EOF){
		if (strcmp(buff,"hello")==0){
			printf("The word is there");
			break;
		}
	}
	
	close(sockfd);
}

