#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_BUF_SIZE UINT16_MAX

void die(const char *msg) {
  perror(msg);
  exit(EXIT_FAILURE);
}

typedef struct Request {
  char body_buf[MAX_BUF_SIZE];
  uint16_t body_len;
} Request;

int main() {
  int s = socket(AF_INET, SOCK_STREAM, 0);

  struct sockaddr_in addr = {0};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(8080);

  int bind_res = bind(s, (struct sockaddr *)&addr, sizeof(addr));
  if (bind_res != 0) {
    die("bind failed");
  }

  int listen_res = listen(s, 1);
  if (listen_res != 0) {
    die("listen failed");
  }

  for (;;) {
    int sock_fd = accept(s, NULL, NULL);
    printf("new conn established\n");

    Request req = {0};

    while ((req.body_len = read(sock_fd, req.body_buf, sizeof(req.body_buf))) >
           0) {
      printf("req size is %d bytes\n", req.body_len);

      printf("%.*s\n", req.body_len, req.body_buf);
      write(sock_fd, req.body_buf, req.body_len);
    }

    close(sock_fd);
    printf("closed connection\n");
  }

  close(s);
}
