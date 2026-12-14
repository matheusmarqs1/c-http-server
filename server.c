#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT "8080"  
#define BACKLOG 10     


int main(void){
    int sockfd, status;
    struct addrinfo hints, *res;

    // first, load up address structs with getaddrinfo():
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM; 
    hints.ai_flags = AI_PASSIVE;

    status = getaddrinfo(NULL, PORT, &hints, &res);

    if(status != 0){
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(status));
        return 1;
    }

    // make a socket:
    sockfd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);

    if(sockfd == -1){
        fprintf(stderr, "socket: %s\n", strerror(errno));
        return 2;
    }


    // bind it to the port we passed in to getaddrinfo():
    if(bind(sockfd, res->ai_addr, res->ai_addrlen) == -1){
        fprintf(stderr, "bind: %s\n", strerror(errno));
        return 3;
    }

    freeaddrinfo(res);

    if(listen(sockfd, BACKLOG) == -1){
        fprintf(stderr, "listen: %s\n", strerror(errno));
        return 4;
    }

    printf("Server is listening on port %s...\n", PORT);

    return 0;

}