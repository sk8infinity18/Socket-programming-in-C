#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<netinet/in.h>
#define MAXSIZE 90

typedef struct employee{
    int id;
    char name[100];
    int salary;
    int exp;
}emp;
    
emp e[5]={
{1,"Abhinav", 90000,5}, {2, "Ritwik", 85000,4},{3, "John", 185000,7} 
};
    
main()
{
int sockfd,newsockfd,retval;
socklen_t actuallen;
int recedbytes,sentbytes;
struct sockaddr_in serveraddr,clientaddr;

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

//code
int r=1;
while(r){
int c;
recv(newsockfd, &c, sizeof(c),0);
printf("Option Selected!");

int id;
char name[100];
int salary;
int exp;
emp temp;
int count=3;
switch(c){
    case 1:
    //Add
    recv(newsockfd, &temp, sizeof(temp),0);
    e[count++]= temp;
    printf("Employee Added!");
    send(newsockfd, e, sizeof(e),0);
    send(newsockfd, &count, sizeof(count),0);
    printf("Details sent!");
    case 2:
    //Delete
    // recv(sockfd, &id, sizeof(id),0);
    // int x=0;
    // for (int i = 0; i < count; i++){
    //     if (e[count].id==id){
    //         x=i;
    //         for (int i = x; i < count; i++){
    //             e[x]=e[x+1];
    //         }
    //         count--;
    //     }
    //     break;
    // }
    
    case 3:
    for (int i = 0; i < count; i++){
        if (e[i].exp>5){
            e[i].salary+= 0.1*(e[i].salary); 
        }
    }
    char msg[20]="Updated!";
    send(newsockfd,msg, sizeof(msg),0);
    break;

    case 4:
    send(newsockfd, e, sizeof(e),0);
    send(newsockfd, &count, sizeof(count),0);
    printf("Details sent!");
    break;

    case 5:
    r=0;
    printf("Session ended from client side!");
    break;
}
}
close(sockfd);
close(newsockfd);
}

