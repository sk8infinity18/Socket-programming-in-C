#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/socket.h>
#include<sys/types.h>
#include<netinet/in.h>

typedef struct employee{
    int id;
    char name[100];
    float salary;
    char loc[100]; 
}emp;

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
if(newsockfd==-1){
close(sockfd);
}

//code
int c;
recv(newsockfd, &c, sizeof(c),0);
printf("Option selected!\n");

emp e;
char str[100];
FILE* fp;
recv(newsockfd, str, sizeof(str),0);
printf("File recieved!\n");

int id;
char name[100];
float salary;
char loc[100]; 
FILE* tp;
switch(c){
    case 1:
    recv(newsockfd, str, sizeof(str),0);
    recv(newsockfd, &e, sizeof(e),0);
    
    fp= fopen(str, "a");
    fprintf(fp, "%d %s %.2f %s\n", e.id, e.name, e.salary, e.loc);
    printf("Employee added!");
    fclose(fp);
    break;

    case 2:
    //Search
    fp=fopen(str, "r");
    recv(newsockfd, name, sizeof(name),0);
    while (fscanf(fp, "%d %s %f %s", &e.id, e.name, &e.salary, e.loc)!= EOF){
        if (strcmp(e.name,name)==0){
            send(newsockfd, &e.salary, sizeof(e.salary),0);
            fclose(fp);
            printf("Details sent!");
            break;
        }
    }
    
    case 3:
    //Update
    recv(newsockfd, &id, sizeof(id),0);
    recv(newsockfd, loc, sizeof(loc),0);

    fp= fopen(str, "r");
    tp= fopen("temp.txt", "w");

    while(fscanf(fp,"%d %s %f %s", &e.id, e.name, &e.salary, e.loc)!= EOF){

        if (e.id==id){
            strcpy(e.loc,loc);
        }
        fprintf(tp, "%d %s %.2f %s\n", e.id, e.name, e.salary, e.loc);
    }
    
    fclose(fp);
    fclose(tp);
    remove(str);
    rename("temp.txt", str);
    printf("Updated!");
    break;

    case 4:
    //Delete by Id
    fp= fopen(str, "r");
    tp= fopen("temp.txt", "w");
    
    recv(newsockfd, &id, sizeof(id),0);
    while (fscanf(fp, "%d %s %f %s", &e.id, e.name, &e.salary, e.loc)!= EOF){
        if (e.id!=id){
           fprintf(tp,"%d %s %.2f %s\n", e.id, e.name, e.salary, e.loc );
        }
    }
    
    fclose(fp);
    fclose(tp);
    remove(str);
    rename("temp.txt", "new.txt");
    printf("Entry deleted!");
    break;
    
    case 5:
    //View all
    fp= fopen(str, "r");
    char buff[1024];
    while (fgets(buff, sizeof(buff), fp)){
        send(newsockfd, buff, sizeof(buff),0);
    }
    printf("Details sent!");
    break;

    case 6:
    printf("Session Ended By Client");
    break;
}

close(sockfd);
close(newsockfd);
}


