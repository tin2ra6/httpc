#include "httpc.h"
#include "include/request.h"
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void die(const char *msg) {
  perror(msg);
  exit(EXIT_FAILURE);
}

int main() {
  signal(SIGPIPE, SIG_IGN);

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
    if (sock_fd < 0) {
      perror("accept");
      break;
    }

    char err_msg_buf[255];
    RequestStatus init_status =
        req_init(&req, sock_fd, err_msg_buf, sizeof(err_msg_buf));

    switch (init_status) {
    case ReqErrSys:
      perror("req_init");
      write(sock_fd, "Server error", strlen("Server error"));
      break;
    case ReqErrBad:
      write(sock_fd, err_msg_buf, strlen(err_msg_buf));
      break;
    case ReqClosed:
      break;
    case ReqOk:
      write(sock_fd, "Ok", 2);
    }

    close(sock_fd);
  }

  close(s);
}
