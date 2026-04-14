#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // 1. Create socket
    // AF_INET = IPv4, SOCK_STREAM = TCP
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        return 1;
    }

    // 2. Bind socket to address & port
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;       // Listen on all interface
    address.sin_port = htons(PORT);  // htons: bytes order

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind");
        return 1;
    }

    // 3. Start listeting 
    listen(server_fd, 5);
    printf("Server listens port %d...\n", PORT);

    // 4. Accept one connection
    client_fd = accept(server_fd, NULL, NULL);
    if (client_fd < 0) {
        perror("accept");
        return 1;
    }
    printf("Client connected!\n");

    // 5. Read and make echo-answers in cycle
    while ((bytes_read = read(client_fd, buffer, BUFFER_SIZE)) > 0)
        write(client_fd, buffer, bytes_read);

    close(client_fd);
    close(server_fd);
    return 0;
}
