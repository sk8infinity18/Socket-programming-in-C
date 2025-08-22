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
    float salary;
    char loc[100]; 
}emp;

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
printf("%i",sockfd);
serveraddr.sin_family=AF_INET;
serveraddr.sin_port=htons(3388);
serveraddr.sin_addr.s_addr=inet_addr("127.0.0.1");
retval=connect(sockfd,(struct sockaddr*)&serveraddr,sizeof(serveraddr));
if(retval==-1){
printf("Connection error");
}
//code

emp e;
printf("Welcome to Employee Management System!");
printf("1. Add\n 2. Search by id\n 3. Update salary by name\n 4. Delete an entry\n 5. View all data\n6. Exit\n");
printf("Enter your choice\n");

//id, name, sal,loc
int c;
scanf("%d", &c);
send(sockfd, &c, sizeof(c),0);

FILE* fp;
char str[100];
char buffer[1024];

int id;
char name[100];
float salary;
char loc[100]; 
//send file name
printf("Enter filename: ");
scanf("%s", str);
send(sockfd, str, sizeof(str),0);
switch(c){
    case 1:
    //Add
    
    printf("Enter employee details ");
    scanf("%d %s %f %s", &e.id, e.name, &e.salary, e.loc);
    send(sockfd, &e, sizeof(e),0);

    case 2:
    // Search name, return salary
    printf("Enter name: ");
    scanf("%s", name);
    send(sockfd, name, sizeof(name),0);
    recv(sockfd, &salary, sizeof(salary),0);
    
    printf("Salary of %s is %.2f", name, salary);
    break;
    
    case 3:
    //Update city

    printf("Enter id and its new city: ");
    scanf("%d %s", &id, loc);

    send(sockfd, &id, sizeof(id),0);
    send(sockfd, loc, sizeof(loc),0);
    break;
    
    case 4:
    //Delete
    printf("Enter its id: ");
    scanf("%d", &id);
    send(sockfd, &id, sizeof(id),0);

    case 5:
    //View all
    while (recv(sockfd, buffer, sizeof(buffer),0)>0){
        printf("%s", buffer);
    }
    break;

    case 6:
    printf("Thank You");
    break;
}

close(sockfd);
}