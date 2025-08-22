#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#define MAXSIZE 90

int search(int arr[], int n, int target)
{
    for (int i = 0; i < n; i++){
        if (arr[i] == target){
            return i;
        }
    }

    return -1;
}
void sort(int arr[], int n){
    for (int i = 0; i < n; i++){
        for (int j = 1; j < n-i; j++){
            if (arr[j-1]>arr[j]){
                int temp =arr[j-1];
                arr[j-1]=arr[j];
                arr[j]=temp;
            }   
        }
    }
}
main()
{
    int sockfd, newsockfd, retval;
    socklen_t actuallen;
    int recedbytes, sentbytes;
    struct sockaddr_in serveraddr, clientaddr;

    char buff[MAXSIZE];
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1)
    {
        printf("\nSocket creation error");
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(3388);
    serveraddr.sin_addr.s_addr = htons(INADDR_ANY);
    retval = bind(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr));
    if (retval == 1)
    {
        printf("Binding error");
        close(sockfd);
    }

    retval = listen(sockfd, 1);
    if (retval == -1)
    {
        close(sockfd);
    }

    actuallen = sizeof(clientaddr);
    newsockfd = accept(sockfd, (struct sockaddr *)&clientaddr, &actuallen);

    if (newsockfd == -1)
    {
        close(sockfd);
    }

    // CODE
    
    int c, n,t;
    

    recv(newsockfd, &c, sizeof(c), 0);
    recv(newsockfd, &n, sizeof(n), 0);

    //dma the array after recieving the size(n)
    int *arr = (int *)malloc(n * sizeof(int));
    recv(newsockfd, arr, n*sizeof(int), 0);

    switch (c){
    case 1:
        recv(newsockfd, &t, sizeof(t), 0);
        int res= search(arr,n,t);
        send(newsockfd, &res, sizeof(res), 0);
        break;
    case 2: 
        
        sort(arr,n);
        send(newsockfd, arr, n * sizeof(int), 0);
        break;
    case 4: close(sockfd);
            close(newsockfd);
    }

    close(sockfd);
    close(newsockfd);
}