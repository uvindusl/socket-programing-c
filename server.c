#include <stdio.h>
#include <stdbool.h> 
#include <unistd.h>
#include <sys/socket.h>

int main() {
    int tcp_socket = socket(AF_INET, SOCK_STREAM, 0);

    while (true) {
        printf("%s\n", "Waiting for request");
        sleep(2);
    }
    return 0;
}
