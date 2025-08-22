#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<netinet/in.h>
#define MAXSIZE 90

typedef struct course{
    char cname[100];
    char subcode[100];
    int marks;
} co;

typedef struct student{
    int regno;
    char name[100];
    char addr[100];
    char dept[100];
    int sem;
    co courses[3];
} stu;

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

int main() {  // Changed return type to int
    int sockfd, newsockfd, retval;
    socklen_t actuallen;
    int recedbytes, sentbytes;
    struct sockaddr_in serveraddr, clientaddr;
    
    char buff[MAXSIZE];
    int a = 0;
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd == -1) {
        printf("\nSocket creation error");
        return -1;  // Added return statement
    }
    
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(3388);
    serveraddr.sin_addr.s_addr = htonl(INADDR_ANY);  // Changed htons to htonl
    
    retval = bind(sockfd, (struct sockaddr*)&serveraddr, sizeof(serveraddr));
    if(retval == -1) {  // Changed from retval==1 to retval==-1
        printf("Binding error");
        close(sockfd);
        return -1;  // Added return statement
    }
    
    printf("Server bound to port 3388\n");
    
    retval = listen(sockfd, 1);
    if(retval == -1) {
        printf("Listen error");
        close(sockfd);
        return -1;  // Added return statement
    }
    
    printf("Server listening...\n");
    
    actuallen = sizeof(clientaddr);
    newsockfd = accept(sockfd, (struct sockaddr*)&clientaddr, &actuallen);
    
    if(newsockfd == -1){
        printf("Accept error");
        close(sockfd);
        return -1;  // Added return statement
    }
    
    printf("Client connected\n");
    
    // Receive client's choice
    int c;
    recv(newsockfd, &c, sizeof(c), 0);
    printf("Client selected option %d\n", c);
    
    pid_t p1, p2, p3;
    char name[100];
    char addr[100];
    int reg;
    char dept[100];
    int sem;
    int marks;
    co courses[3];
    int cpid;
    int found = 0;  // Flag to check if record was found
    
    switch (c){
        case 1:
            p1 = fork();
            
            if(p1 == 0){
                // Child process
                recv(newsockfd, &reg, sizeof(reg), 0);
                printf("Child process: Searching for reg no: %d\n", reg);
                
                for (int i = 0; i < 5; i++){
                    if (class[i].regno == reg){
                        found = 1;
                        printf("Found student: %s\n", class[i].name);
                        send(newsockfd, class[i].name, sizeof(class[i].name), 0);
                        send(newsockfd, class[i].addr, sizeof(class[i].addr), 0);
                        cpid = getpid();
                        send(newsockfd, &cpid, sizeof(cpid), 0);
                        printf("Result sent!\n");
                        break;
                    }
                }
                
                if (!found) {
                    printf("Student with reg no %d not found\n", reg);
                    strcpy(name, "Not Found");
                    strcpy(addr, "Not Found");
                    send(newsockfd, name, sizeof(name), 0);
                    send(newsockfd, addr, sizeof(addr), 0);
                    cpid = getpid();
                    send(newsockfd, &cpid, sizeof(cpid), 0);
                }
                
                exit(0);  // Exit child process
            }
            break;
            
        case 2:
            p2 = fork();
            
            if(p2 == 0){
                // Child process
                recv(newsockfd, name, sizeof(name), 0);
                printf("Child process: Searching for name: %s\n", name);
                
                for (int i = 0; i < 5; i++){
                    if (strcmp(class[i].name, name) == 0){
                        found = 1;
                        printf("Found student: %s\n", class[i].name);
                        send(newsockfd, class[i].dept, sizeof(class[i].dept), 0);
                        send(newsockfd, &class[i].sem, sizeof(class[i].sem), 0);
                        cpid = getpid();
                        send(newsockfd, &cpid, sizeof(cpid), 0);
                        printf("Result sent!\n");
                        break;
                    }
                }
                
                if (!found) {
                    printf("Student with name %s not found\n", name);
                    strcpy(dept, "Not Found");
                    sem = 0;
                    send(newsockfd, dept, sizeof(dept), 0);
                    send(newsockfd, &sem, sizeof(sem), 0);
                    cpid = getpid();
                    send(newsockfd, &cpid, sizeof(cpid), 0);
                }
                
                exit(0);  // Exit child process
            }
            break;
            
        case 3:
            p3 = fork();
            
            if(p3 == 0){
                // Child process
                char s[100];
                recv(newsockfd, s, sizeof(s), 0);
                printf("Child process: Searching for subcode: %s\n", s);
                
                for (int i = 0; i < 5; i++){
                    for (int j = 0; j < 3; j++){  // Fixed from i to j
                        if (strcmp(class[i].courses[j].subcode, s) == 0){
                            found = 1;
                            printf("Found course: %s, marks: %d\n", 
                                   class[i].courses[j].cname, 
                                   class[i].courses[j].marks);
                            marks = class[i].courses[j].marks;
                            send(newsockfd, &marks, sizeof(marks), 0);
                            cpid = getpid();
                            send(newsockfd, &cpid, sizeof(cpid), 0);
                            printf("Result sent!\n");
                            break;
                        }
                    }
                    if (found) break;
                }
                
                if (!found) {
                    printf("Course with subcode %s not found\n", s);
                    marks = 0;
                    send(newsockfd, &marks, sizeof(marks), 0);
                    cpid = getpid();
                    send(newsockfd, &cpid, sizeof(cpid), 0);
                }
                
                exit(0);  // Exit child process
            }
            break;
            
        default:
            printf("Invalid choice received from client\n");
            break;
    }
    
    // Wait for child process to finish
    sleep(1);
    
    printf("Server closing connection\n");
    close(newsockfd);
    close(sockfd);
    
    return 0;  // Added return statement
}