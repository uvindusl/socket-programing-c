#include <stdio.h>
#include <stdbool.h> 
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    struct sockaddr_in address;
    socklen_t address_len = sizeof(address);
    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    address.sin_addr.s_addr = INADDR_ANY;

    int tcp_socket = socket(AF_INET, SOCK_STREAM, 0);

    bind(tcp_socket, (struct sockaddr*)&address, sizeof(address));
    
    listen(tcp_socket, 2);

    while (true) {
        printf("%s\n", "Waiting for a request");
        accept(tcp_socket, (struct sockaddr*)&address, &address_len);
        sleep(2);
    }
    
    return 0;
}
