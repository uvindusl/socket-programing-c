#include <stdio.h>
#include <stdbool.h> 
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    struct sockaddr_in address;
    int tcp_socket = socket(AF_INET, SOCK_STREAM, 0);
    
    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    address.sin_addr.s_addr = INADDR_ANY;

    bind(tcp_socket, (struct sockaddr*)&address, sizeof(address));

    while (true) {
        printf("%s\n", "Waiting for request");
        sleep(2);
    }
    return 0;
}
