#include <stdio.h>
#include <stdlib.h>

#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#define BUF_SIZE 1024

void die(const char* msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in addr = { 0 };
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);

    int bind_res = bind(s, (struct sockaddr*)&addr, sizeof(addr));
    if (bind_res != 0) {
        die("bind failed");
    }

    int listen_res = listen(s, 1);
    if (listen_res != 0) {
        die("listen failed");
    }

    int sock_fd = accept(s, NULL, NULL);

    char body_buf[BUF_SIZE];
    int n = 0;
    while ((n = read(sock_fd, body_buf, sizeof(body_buf))) >0){
        write(sock_fd, body_buf, n);
    }

    close(sock_fd);
    close(s);
}
