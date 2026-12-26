#include "./include/server.h"
#include "include/response.h"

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

    Response resp;
    response_init(&resp);
    char out_buf[8192];

    switch (init_status) {
    case ReqErrSys:
      perror("req_init");
      response_add_status_code(&resp, HTTP_INTERNAL_SERVER_ERROR);
      response_add_header(&resp, "Content-Type", "text/plain");
      response_set_body(&resp, "Internal server error");
      response_build(&resp, out_buf, sizeof(out_buf));
      break;
    case ReqErrBad:
      response_add_status_code(&resp, HTTP_BAD_REQUEST);
      response_add_header(&resp, "Content-Type", "text/plain");
      response_set_body(&resp, err_msg_buf);
      response_build(&resp, out_buf, sizeof(out_buf));
      break;
    case ReqClosed:
      break;
    case ReqOk:
      response_add_status_code(&resp, HTTP_OK);
      response_add_header(&resp, "Content-Type", "text/plain");
      response_set_body(&resp, "Ok");
      response_build(&resp, out_buf, sizeof(out_buf));
      break;
    }

    write(sock_fd, out_buf, strlen(out_buf));
    close(sock_fd);
  }

  close(s);
  return 0;
}
