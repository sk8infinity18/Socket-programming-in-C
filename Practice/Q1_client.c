#include<stdio.h>
#include<stdlib.h>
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
printf("%i",sockfd);

serveraddr.sin_family=AF_INET;
serveraddr.sin_port=htons(3388);
serveraddr.sin_addr.s_addr=inet_addr("127.0.0.1");

retval=connect(sockfd,(struct sockaddr*)&serveraddr,sizeof(serveraddr));
if(retval==-1){
printf("Connection error");
}

//code
int n;
printf("Enter the size: ");
scanf("%d", &n);

int* arr= (int*)malloc(n*sizeof(int));

printf("Enter the elements: ");
for (int i = 0; i <n; i++){
    scanf("%d", &arr[i]);
}

    printf("Enter your choice: ");
    printf("1. Search for a num");
    printf("2. Sort the array");
    printf("3. Split to odd and even");
    printf("4. Exit\n");
    int c, res;
    scanf("%d", &c);

    send(sockfd, &c, sizeof(c), 0);
    send(sockfd, &n, sizeof(n), 0);
    send(sockfd, arr,n * sizeof(int), 0);
    switch (c){
    case 1:
        printf("Enter the target num: ");
        int t;
        scanf("%d", &t);
        send(sockfd, &t, sizeof(t), 0);
        recv(sockfd, &res, sizeof(res), 0);
        if(res==-1) printf("Target not found! ");

        else printf("Num found at index: %d", res);
        break;
    

    case 2: 
        send(sockfd, arr, n*sizeof(int), 0);
        recv(sockfd, arr, n*sizeof(int), 0);
        printf("Sorted array: ");
        for (int i = 0; i <n; i++){
            printf("%d ", arr[i]);
        }
        printf("\n");
        break;
    case 4: close(sockfd);

    default: 
        printf("Enter valid choice! ");
        break;
    }


close(sockfd);
}