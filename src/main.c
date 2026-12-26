#include "httpc.h"
#include <stdlib.h>
#include <unistd.h>

void die(const char *msg) {
  perror(msg);
  exit(EXIT_FAILURE);
}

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
    Request req;
    int sock_fd = accept(s, NULL, NULL);
    req_init(&req, sock_fd);
    write(sock_fd, "Ok", 3);
    close(sock_fd);
  }

  close(s);
}
