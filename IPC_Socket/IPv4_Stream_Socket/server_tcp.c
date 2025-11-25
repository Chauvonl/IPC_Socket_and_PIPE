#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<arpa/inet.h>

#define PORT    8888
#define BUFFER_SIZE 1024

int main (){
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    // create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(server_fd < 0){
        perror("error socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // create bind
    if(bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0){
        perror("error bind");
        exit(1);
    }

    //listen
    if(listen(server_fd, 5) < 0){
        perror("error listen");
        exit(1);
    }

    printf("TCP Server listening on port %d...\n", PORT);

    //accept
    client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
    if(client_fd < 0){
        perror("error accept");
        exit(1);
    }

    int n = read(client_fd, buffer, BUFFER_SIZE - 1);
    buffer[n] = '\0';
    printf("Received: %s\n", buffer);

    const char *ack = "ACK from TCP server";
    write(client_fd, ack, strlen(ack));

    close(client_fd);
    close(server_fd);
    return 0;
    
}

