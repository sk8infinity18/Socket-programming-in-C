#include<stdio.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<netinet/in.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<string.h>
#define MAXSIZE 50

typedef struct employee{
int id;
char name[100];
int salary;
int exp;
}emp;

emp e[5];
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
printf("%i",sockfd);
serveraddr.sin_family=AF_INET;
serveraddr.sin_port=htons(3388);
serveraddr.sin_addr.s_addr=inet_addr("127.0.0.1");
retval=connect(sockfd,(struct sockaddr*)&serveraddr,sizeof(serveraddr));
if(retval==-1)
{
printf("Connection error");

}

//code

int r=1;

while (r)
{
printf("Welcome to Employee Management System!\n");
printf("1. Add\n 2. Delete\n 3. Update salary\n 4.View all employees\n 5.Exit\n");
printf("Enter your choice: ");
int c;
scanf("%d", &c);
send(sockfd, &c, sizeof(c),0);

int id;
char name[100];
int salary;
int exp;
emp temp;
int count;

switch(c){
    case 1:
    //Add
    printf("Enter employee details: ");
    scanf("%d %s %d %d", &temp.id,temp.name, &temp.salary,&temp.exp);
    send(sockfd, &temp, sizeof(temp),0);

    recv(sockfd, e, sizeof(e),0);
    recv(sockfd, &count, sizeof(e),0);
    
    for (int i = 0; i<count; i++){
        printf("Employee %d:  \n", i+1);
        printf("Id: %d \n", e[i].id);
        printf("Name: %s \n", e[i].name);
        printf("Salary: %d \n", e[i].salary);
        printf("Experience: %d \n", e[i].exp);
        printf("\n");
    }
    break;
    
    // case 2:
    // //Delete by id
    // printf("Enter employee id: ");
    // scanf("%d", &id);
    // send(sockfd, &id, sizeof(id),0);
    // break;

    case 3:
    //Update salary
    char msg[20];
    recv(sockfd,msg, sizeof(msg),0);
    printf("%s", msg);
    break;
    
    case 4:
    //View all
    recv(sockfd, e, sizeof(e),0);
    recv(sockfd, &count, sizeof(e),0);
    
    for (int i = 0; i<count; i++){
        printf("Employee %d:  \n", i+1);
        printf("Id: %d \n", e[i].id);
        printf("Name: %s \n", e[i].name);
        printf("Salary: %d \n", e[i].salary);
        printf("Experience: %d \n", e[i].exp);
        printf("\n");
    }
    break;

    case 5:
    r=0;
    printf("Thank You!");
    break;
}
}
close(sockfd);
}
