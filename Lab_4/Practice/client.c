#include<stdio.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<netinet/in.h>
#include<arpa/inet.h> 
#include<sys/stat.h>
#include<fcntl.h>
#include<string.h>
#define MAXSIZE 50

typedef struct course{
    char cname[100];
    char subcode[100];
    int marks;
}co;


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

printf("Welcome to Student Database!\n");
printf("Enter your choice: \n1. Reg no\n 2. Name of the student\n 3. Subcode \n");
int c;
scanf("%d", &c);
// while(getchar()!='\n');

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
    //recv name and addr
    recv(sockfd, name, sizeof(name), 0);
    recv(sockfd, addr, sizeof(addr), 0);
    recv(sockfd, &cpid, sizeof(cpid), 0);

    printf("Name : %s", name);
    printf("Address : %s", addr);
    // puts(name);
    // puts(addr);

    break;
    case 2:
    printf("Enter name: ");
    gets(name);

    send(sockfd, name, sizeof(name), 0);
    
    //recv details(Dept.,Semester and Courses Registered)along with the PID of the child process.
    recv(sockfd, dept, sizeof(dept), 0);
    recv(sockfd, &sem, sizeof(sem), 0);
    recv(sockfd, &cpid, sizeof(cpid), 0);
    // recv(sockfd, &courses, sizeof(name), 0);
    
    printf("Dept, sem : %s %d \n" ,dept, sem);
    break;

    case 3:

    printf("Enter subcode: ");
    char s[100];
    scanf("%s", s);

    send(sockfd, s, sizeof(s), 0);
    
    //recv marks obtained
    recv(sockfd, &marks, sizeof(marks), 0);
    recv(sockfd, &cpid, sizeof(cpid), 0);

    printf("Marks obtained: %d", marks);
    break;
}
printf("Child pid: %d", cpid);

printf("Thanks for using Student DB!");
close(sockfd);
}
