#include "./include/server.h"

int server_start(Server *server) {
  int s = socket(AF_INET, SOCK_STREAM, 0);

  struct sockaddr_in addr = {0};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(8080);

  int bind_res = bind(s, (struct sockaddr *)&addr, sizeof(addr));
  if (bind_res != 0) {
    perror("bind");
    return -1;
  }

  int listen_res = listen(s, 1);
  if (listen_res != 0) {
    perror("listen");
    return -1;
  }

  for (;;) {
    Request req;
    int sock_fd = accept(s, NULL, NULL);
    if (sock_fd < 0) {
      perror("accept");
      return -1;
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
  return 0;
}
