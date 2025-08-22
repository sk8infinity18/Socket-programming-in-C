#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h> 
#include<sys/socket.h>
#include<sys/types.h>
#include<netinet/in.h>
#define MAXSIZE 90

typedef struct course{
    char cname[100];
    char subcode[100];
    int marks;
}co;

typedef struct student{
    int regno;
    char name[100];
    char addr[100];
    char dept[100];
    int sem;
    co courses[3];
}stu;

stu class[5] = {
    {1001, "Amit", "Delhi", "CSE", 5,
        {{"Data Structures", "CS201", 85}, {"Operating Systems", "CS301", 78}, {"Computer Networks", "CS401", 90}}},

    {1002, "Priya", "Mumbai", "ECE", 4,
        {{"Microprocessors", "EC202", 88}, {"Digital Electronics", "EC302", 76}, {"Signals & Systems", "EC402", 84}}},

    {1003, "Rohan", "Bangalore", "MECH", 6,
        {{"Thermodynamics", "ME203", 82}, {"Fluid Mechanics", "ME303", 79}, {"Machine Design", "ME403", 88}}},

    {1004, "Sneha", "Chennai", "CIVIL", 3,
        {{"Structural Analysis", "CV204", 80}, {"Soil Mechanics", "CV304", 85}, {"Transportation Engg", "CV404", 82}}},

    {1005, "Rahul", "Hyderabad", "IT", 7,
        {{"Software Engineering", "IT205", 91}, {"Database Systems", "IT305", 89}, {"Cyber Security", "IT405", 93}}}
};


main()
{
int sockfd,newsockfd,retval;
socklen_t actuallen;
int recedbytes,sentbytes;
struct sockaddr_in serveraddr,clientaddr;

char buff[MAXSIZE];
int a=0;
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
pid_t p1,p2,p3;
char name[100];
char addr[100];
int reg;
char dept[100];
int sem;
int marks;
co courses[3];
int cpid;

int c;
recv(newsockfd, &c, sizeof(c),0);
printf("Recieved! option %d", c);

switch (c){
case 1:
    printf("Yo");
    p1=fork();
    if (p1<0){
        printf("Fork failed!");
    }
    
    if(p1==0){
        recv(newsockfd, &reg, sizeof(reg), 0);
        printf("Entered case 1");
        for (int i = 0; i < 5; i++){
            if (class[i].regno==reg){
                printf("Found!");
                send(newsockfd, class[i].name, sizeof(class[i].name), 0);
                send(newsockfd, class[i].addr, sizeof(class[i].addr), 0);
                cpid= getpid();
                send(newsockfd, &cpid, sizeof(cpid), 0);
                printf("Result sent!");
                break;
            }
            exit(0);
        }
    }
    break;

    case 2:
    p2=fork();

    if(p2==0){
        recv(newsockfd, name, sizeof(name), 0);
        for (int i = 0; i < 5; i++){
            if (strcmp(class[i].name,name)==0){
                send(newsockfd, class[i].dept, sizeof(class[i].dept), 0);
                send(newsockfd, &class[i].sem, sizeof(class[i].sem), 0);
                cpid= getpid();
                send(newsockfd, &cpid, sizeof(cpid), 0);
            }
        }
    }
    printf("Result sent!");
    break;

    case 3:
    p3=fork();

    if(p3==0){
        char s[100];
        recv(newsockfd, s, sizeof(s), 0);
        for (int i = 0; i < 5; i++){
            for (int j = 0; j < 3; i++){
                if (strcmp(class[i].courses[j].subcode, s)==0){
                    send(newsockfd,&class[i].courses[j].marks, sizeof(class[i].courses[j].marks), 0);
                    cpid= getpid();
                    send(newsockfd, &cpid, sizeof(cpid), 0);
                }
            }
        }
    }
    printf("Result sent!");
    break;
    
default:
    break;
}
close(sockfd);
close(newsockfd);
}

