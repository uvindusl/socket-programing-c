#include <stdio.h>
#include <stdbool.h> 
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>

int main() {
    char buffer[1024] = {0};
    struct sockaddr_in address;
    socklen_t address_len = sizeof(address);
    address.sin_family = AF_INET;
    address.sin_port = htons(8080);
    address.sin_addr.s_addr = INADDR_ANY;

    char* response = "HTTP/1.1 200 OK\r\n"
                     "Content-Type: text/plain\r\n"
                     "\r\n"
                     "Hello from server!";

    int tcp_socket = socket(AF_INET, SOCK_STREAM, 0);

    bind(tcp_socket, (struct sockaddr*)&address, sizeof(address));
    
    listen(tcp_socket, 2);

    while (true) {
        printf("Waiting for a request\n");
        int client = accept(tcp_socket, (struct sockaddr*)&address, &address_len);
        if (client >= 0) {
            printf("Client Connected\n");
            int request = read(client, buffer, 1024 - 1);
            printf("%s\n", buffer);
            send(client, response, strlen(response), 0);
            printf("%s\n", "Respons Sent to the Client");
            close(client);
            memset(buffer, 0, sizeof(buffer)); 
        }
        printf("\n");
        printf("\n");
        printf("\n");
    }    

    return 0;
}
